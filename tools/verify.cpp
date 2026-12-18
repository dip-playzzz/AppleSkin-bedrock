// Runs the mod's own resolver (src/runtime/Image.cpp) against a libminecraftpe.so file without a device.
// Build it on Android/Termux (or with the NDK):
//   clang++ -std=c++20 -O2 -DAPPLESKIN_TESTING -Iinclude -Isrc tools/verify.cpp src/runtime/Image.cpp -llog -o verify
//   ./verify /path/to/libminecraftpe.so
// It maps the library's segments, applies its relative relocations, and prints the resolved targets.
// Exit status 0 means every signature, vtable and layout check passed for that build.
// With --hooked it also rewrites the first bytes of every function the mod hooks (as another mod's inline
// hook would) and checks that the mod still resolves to the same targets.
#ifndef APPLESKIN_TESTING
#define APPLESKIN_TESTING 1
#endif
#include "runtime/Image.hpp"
#include <elf.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <cstdint>
#include <cstdio>
#include <dlfcn.h>
#include <cstring>
#include <vector>
namespace appleskin { struct ImageTestAccess { static void set(Image& i, std::uintptr_t b, std::uintptr_t e, unsigned f) { i.segments.push_back({b, e, f}); } }; }
using namespace appleskin;
namespace {
// Mirror of struct __android_log_message (Android 11+), so the mod's log lines show up in the terminal.
struct LogMessage { std::size_t size; std::int32_t buffer; std::int32_t priority; const char* tag; const char* file; std::uint32_t line; const char* message; };
void toTerminal(const LogMessage* message) { std::fprintf(stderr, "[%s] %s\n", message->tag, message->message); }
}
int main(int argc, char** argv) {
    if (argc < 2) { std::fprintf(stderr, "usage: %s libminecraftpe.so [--hooked]\n", argv[0]); return 2; }
    const bool hooked = argc > 2 && std::strcmp(argv[2], "--hooked") == 0;
    int fd = open(argv[1], O_RDONLY); struct stat st; fstat(fd, &st);
    auto* file = static_cast<std::uint8_t*>(mmap(nullptr, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0));
    auto* eh = reinterpret_cast<Elf64_Ehdr*>(file);
    auto* ph = reinterpret_cast<Elf64_Phdr*>(file + eh->e_phoff);
    std::uint64_t top = 0;
    for (int i = 0; i < eh->e_phnum; ++i) if (ph[i].p_type == PT_LOAD) top = std::max<std::uint64_t>(top, ph[i].p_vaddr + ph[i].p_memsz);
    top = (top + 0xfff) & ~0xfffull;
    auto* mem = static_cast<std::uint8_t*>(mmap(nullptr, top, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0));
    Image image;
    for (int i = 0; i < eh->e_phnum; ++i) if (ph[i].p_type == PT_LOAD) {
        std::memcpy(mem + ph[i].p_vaddr, file + ph[i].p_offset, ph[i].p_filesz);
        ImageTestAccess::set(image, reinterpret_cast<std::uintptr_t>(mem) + ph[i].p_vaddr,
            reinterpret_cast<std::uintptr_t>(mem) + ph[i].p_vaddr + ph[i].p_memsz, ph[i].p_flags);
    }
    auto* sh = reinterpret_cast<Elf64_Shdr*>(file + eh->e_shoff);
    std::size_t relocs = 0;
    for (int i = 0; i < eh->e_shnum; ++i) if (sh[i].sh_type == SHT_RELA) {
        auto* r = reinterpret_cast<Elf64_Rela*>(file + sh[i].sh_offset);
        for (std::size_t k = 0; k < sh[i].sh_size / sizeof(Elf64_Rela); ++k)
            if (ELF64_R_TYPE(r[k].r_info) == 1027) { *reinterpret_cast<std::uint64_t*>(mem + r[k].r_offset) = reinterpret_cast<std::uint64_t>(mem) + r[k].r_addend; ++relocs; }
    }
    std::fprintf(stderr, "mapped %s: %zu relative relocations applied\n", argv[1], relocs);
    if (const auto setLogger = reinterpret_cast<void (*)(void (*)(const LogMessage*))>(dlsym(RTLD_DEFAULT, "__android_log_set_logger"))) setLogger(toTerminal);
    Targets t;
    const bool ok = image.resolve(t);
    const auto rel = [&](const void* p) { return p ? reinterpret_cast<std::uintptr_t>(p) - reinterpret_cast<std::uintptr_t>(mem) : 0; };
    const auto relf = [&](auto f) { return rel(reinterpret_cast<const void*>(f)); };
    std::printf("resolve = %s\n", ok ? "OK" : "FAILED");
    if (ok) {
        std::printf("hunger %#lx heart %#lx hover %#lx text %#lx textView %#lx finish %#lx fontDraw %#lx\n", rel(t.hunger), rel(t.heart), rel(t.hover), rel(t.text), rel(t.textView), rel(t.finish), rel(t.fontDraw));
        std::printf("lookup %#lx value %#lx maximum %#lx meshValid %#lx position %#lx hasEffect %#lx level %#lx gameRule %#lx\n", relf(t.lookup), relf(t.value), relf(t.maximum), relf(t.meshValid), relf(t.position), relf(t.hasEffect), relf(t.level), relf(t.gameRule));
        std::printf("batch %#lx batchSwapped %#lx exhComponent %#lx componentById %#lx\n", relf(t.batch), relf(t.batchSwapped), relf(t.exhaustionComponent), relf(t.componentById));
        std::printf("keys hunger %#lx saturation %#lx exhaustion %#lx health %#lx\n", rel(t.hungerKey), rel(t.saturationKey), rel(t.exhaustionKey), rel(t.healthKey));
        std::printf("layout heart vis %#zx tex %#zx mesh %#zx pos %#zx end %#zx full %#zx half %#zx | player slot %zu options slot %zu profile slot %zu\n",
            t.layout.heartVisible, t.layout.heartTextures, t.layout.heartMeshes, t.layout.heartPositions, t.layout.heartPositionsEnd,
            t.layout.heartFullType, t.layout.heartHalfType, t.layout.localPlayerSlot, t.layout.clientOptionsSlot, t.layout.optionsUiProfileSlot);
    }
    if (ok && hooked) {
        // ldr x16, #8; br x16; <8-byte address>: what an inline hook leaves at the start of a function
        for (const void* target : {t.hunger, t.heart, t.hover, t.text, t.textView, t.finish}) {
            auto* code = reinterpret_cast<std::uint32_t*>(const_cast<void*>(target));
            code[0] = 0x58000050; code[1] = 0xd61f0200; code[2] = 0xdeadbeef; code[3] = 0x0000ffff;
        }
        Targets again;
        const bool same = image.resolve(again) && again.hunger == t.hunger && again.heart == t.heart && again.hover == t.hover &&
            again.text == t.text && again.textView == t.textView && again.finish == t.finish;
        std::printf("with other mods' hooks already installed: %s\n", same ? "OK (same targets)" : "FAILED");
        return same ? 0 : 1;
    }
    return ok ? 0 : 1;
}
