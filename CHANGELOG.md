# Changelog

## 1.2.3

- On Minecraft 26.70 and newer, the mod no longer fails to find its hook targets when another mod has already hooked the same function. The hunger and heart renderers, item tooltip and UI text functions are now matched past their first 20 bytes, which is where an inline hook writes its trampoline. Loading AppleSkin first is still the safest order, but it is no longer required for the mod to start.
- `tools/verify.cpp --hooked` simulates other mods' hooks on every function AppleSkin hooks and checks that the same targets still resolve. The old signatures fail this check; the new ones pass on 26.66, 26.70 and 26.71.
- README: add a Troubleshooting section.

## 1.2.1

- Add Minecraft Bedrock 26.71 support. The 26.71 layout is the same as 26.70 (every vtable slot, field offset and function body that the mod depends on is unchanged), so this release shares the `v70` layout.
- Rebuild the `HealthRead` signature so it no longer depends on the address of the health attribute key, which moves every build and was the only thing that broke in 26.71. It matches 26.70 and 26.71.
- Add `lip.toml` and a CI step that publishes `AppleSkin.mcmod` (the flat package LeviMC Resources installs) next to the `.levipack`. `scripts/check_release.py` fails the build unless the tag, `lip.toml`, `manifest.json`, `levimod.json`, `xmake.lua` and `Build.hpp` all carry the same version.
- `tools/verify.cpp` now prints the mod's log lines to the terminal on Android 11+, so a failed check says which one failed.

## 1.2.0

- Add Minecraft Bedrock 26.70 support. 26.70 needed real changes, not just a version bump:
  - RTTI type names are gone, so vtables are found from function pointers and the hooks use function-start signatures (new `v70` signature set; 26.60 / 26.66 keep working through the old set).
  - Heart renderer fields moved by +0x10 and its mesh loop was refactored; offsets are now per-layout (`Targets::layout`).
  - The item vtable lost a virtual (hover slot 55 -> 54), and the client instance vtable was reordered (local player slot 31 -> 14, options slot 173 -> 149).
  - The batch submit function takes `(positions, count)` instead of `(count, positions)`, and component lookup takes `(registry, entity id)`; both are handled without changing the 26.66 path.
- Add `tools/verify.cpp`, which runs the mod's own resolver against a `libminecraftpe.so` so a new build can be checked on a phone before releasing.
- `inspect_minecraft.py` only reads the RTTI-era signatures and says so when a build has no RTTI.
- 26.70 support is verified against the library only, not yet on a device.

## 1.1.1

- Add Minecraft Bedrock 26.66 support. All 19 signatures still match exactly once and all vtable slots and field offsets are unchanged, so no hooking code changed (see `docs/compat/26.66.json`).
- `inspect_minecraft.py --verify` now mirrors the mod's runtime layout validation (37 checks) and actually fails when a check fails; previously the check results did not affect the exit status.
- Log the supported Minecraft version when the native layout check fails.
- Tag-triggered GitHub releases; add `scripts/requirements.txt`; refresh the README.

## 1.1.0

- Initial release for Minecraft Bedrock 26.60.
