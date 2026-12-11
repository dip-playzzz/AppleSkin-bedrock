# Changelog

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
