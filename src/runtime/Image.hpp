#pragma once

#include <appleskin/Native.hpp>
#include <vector>

namespace appleskin {
namespace pattern { struct Signature; }
class Image {
public:
    bool locate();
    bool contains(std::uintptr_t address, std::size_t bytes, unsigned flags) const;
    std::uintptr_t vtable(std::string_view type, std::size_t slots) const;
    std::uintptr_t branch(std::uintptr_t address) const;
    std::uintptr_t addressPair(std::uintptr_t address, unsigned reg) const;
    bool resolve(Targets& targets) const;
private:
#ifdef APPLESKIN_TESTING
    friend struct ImageTestAccess;
#endif
    struct Segment { std::uintptr_t begin{}, end{}; unsigned flags{}; };
    bool signatures(const pattern::Signature* list, std::size_t count, bool quiet, std::vector<std::uintptr_t>& matches) const;
    bool resolveLegacy(const std::vector<std::uintptr_t>& at, Targets& output) const;
    bool resolveV70(const std::vector<std::uintptr_t>& at, Targets& output) const;
    std::vector<std::uintptr_t> slotsPointingTo(std::uintptr_t target) const;
    std::vector<Segment> segments;
};
}
