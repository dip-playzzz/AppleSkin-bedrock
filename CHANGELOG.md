# Changelog

## 1.1.1

- Add Minecraft Bedrock 26.66 support. All 19 signatures still match exactly once and all vtable slots and field offsets are unchanged, so no hooking code changed (see `docs/compat/26.66.json`).
- `inspect_minecraft.py --verify` now mirrors the mod's runtime layout validation (37 checks) and actually fails when a check fails; previously the check results did not affect the exit status.
- Log the supported Minecraft version when the native layout check fails.
- Tag-triggered GitHub releases; add `scripts/requirements.txt`; refresh the README.

## 1.1.0

- Initial release for Minecraft Bedrock 26.60.
