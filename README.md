# AppleSkin (Bedrock)

AppleSkin is an open-source native mod for Minecraft Bedrock on Android, made for [LeviLauncher](https://github.com/LiteLDev/LeviLaunchroid) and inspired by the Java [AppleSkin mod](https://github.com/squeek502/AppleSkin).

## Features

- Hunger, saturation, and healing previews while holding food
- Saturation outlines and an optional exhaustion bar
- Food values in item tooltips
- Classic and Pocket UI support
- Mod-menu settings with persistent configuration

## Requirements

- Android 9 or newer and a 64-bit ARM device (`arm64-v8a`)
- [LeviLauncher](https://github.com/LiteLDev/LeviLaunchroid) to load the mod
- Minecraft Bedrock **26.60**, **26.66**, **26.70** or **26.71**

## Compatibility

| Minecraft | AppleSkin | Status |
| --------- | --------- | ------ |
| 26.71     | 1.2.1     | Resolver and layout checks pass against the library ([report](docs/compat/26.71.json)); not yet confirmed on a device |
| 26.70     | 1.2.0+    | Resolver and layout checks pass against the library ([report](docs/compat/26.70.json)); not yet confirmed on a device |
| 26.66     | 1.1.1+    | Signatures and layout checks pass ([report](docs/compat/26.66.json)); not yet confirmed on a device |
| 26.60     | 1.1.0+    | Supported |

The mod finds game functions by byte signature and validates the native layout at load time. If the layout does not match, it logs `Native layout does not match Minecraft ...` (tag `AppleSkin`) and stays inactive instead of hooking blindly.

## Installation

1. Install LeviLauncher.
2. Import `AppleSkin.levipack` through the launcher's mod manager and enable it.
3. Launch Minecraft through LeviLauncher.

## Build

Requires Android NDK r28c, xmake, and Python 3.

```sh
xmake f -y -p android -a arm64-v8a -m release --ndk=/path/to/android-ndk-r28c --ndk_sdkver=28
xmake -y
```

The build produces `libappleskin.so` and `AppleSkin.levipack`.

## Supporting a new Minecraft version

Extract `libminecraftpe.so` (arm64-v8a) from the APK, then run the mod's own resolver against it. On Android/Termux:

```sh
clang++ -std=c++20 -O2 -DAPPLESKIN_TESTING -Iinclude -Isrc tools/verify.cpp src/runtime/Image.cpp -llog -o verify
./verify /path/to/libminecraftpe.so
```

It prints which layout matched and where every target resolved, and exits non-zero if any signature, vtable or field check fails. The mod carries two layouts: the 26.60 / 26.66 one (RTTI based) and the 26.70 one (`namespace v70` in `Patterns.hpp`, built from function-start signatures because 26.70 has no RTTI names).

If a build fails, `scripts/inspect_minecraft.py` helps rebuild signatures (`--disassemble ADDR`, `--signature-at ADDR --verify`); its `--verify` covers the RTTI-era layout only. When `verify` passes, add the version to `manifest.json`, `levimod.json`, `Build.hpp` and the table above, and add a record under `docs/compat/`. Do not commit the game library itself.

## Troubleshooting

**Nothing shows up, or it stops working.** Another mod is usually in the way.
- Put AppleSkin **first** in the LeviLauncher load order. Mods that hook the same game functions (the hunger and heart HUD, item tooltips, or UI text drawing) can interfere when they load before it.
- Remove other HUD or tooltip mods one at a time to find the conflict.
- AppleSkin 1.2.3 and newer finds its targets even when another mod has already hooked them, but two mods hooking the same function can still collide, so load order still matters.

**Check the log.** Lines tagged `AppleSkin` say what happened. `Using the Minecraft 26.70 layout` (or `26.60 / 26.66`) means it started. `No supported Minecraft layout found` or `layout mismatch: ...` means your Minecraft build is not supported yet; please open an issue with the version number.

## Releases

Pushing a tag such as `v1.2.1` builds the mod in GitHub Actions and attaches `AppleSkin.mcmod`, `AppleSkin.levipack` and `libappleskin.so` to a GitHub release. The tag must match the version in `lip.toml`, `manifest.json`, `levimod.json`, `xmake.lua` and `Build.hpp` (`python scripts/check_release.py vX.Y.Z` checks this; CI runs it first).

## Credits

Made by **[dip-playzzz](https://github.com/dip-playzzz)**, **TheRealBatu** & **MrPokeG**.

## License

AppleSkin is licensed under the [GNU General Public License v3.0](LICENSE).
