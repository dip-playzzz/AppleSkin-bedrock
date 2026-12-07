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
- Minecraft Bedrock **26.60** or **26.66**

## Compatibility

| Minecraft | AppleSkin | Status |
| --------- | --------- | ------ |
| 26.66     | 1.1.1     | Signatures and layout checks pass statically ([report](docs/compat/26.66.json)); not yet confirmed on a device |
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

Extract `libminecraftpe.so` (arm64-v8a) from the APK, then:

```sh
pip install -r scripts/requirements.txt
python scripts/inspect_minecraft.py --library libminecraftpe.so --verify
```

`--verify` exits non-zero unless every signature in `src/runtime/Patterns.hpp` matches exactly once and every vtable slot and field offset in `include/appleskin/Build.hpp` checks out; it mirrors the validation the mod performs at runtime. If a signature breaks, `--disassemble ADDR` and `--signature-at ADDR --verify` help regenerate it. When it passes, add the version to `manifest.json`, `levimod.json`, `Build.hpp`, and the table above. Do not commit the game library itself.

## Releases

Pushing a tag such as `v1.1.1` builds the mod in GitHub Actions and attaches `AppleSkin.levipack` and `libappleskin.so` to a GitHub release.

## Credits

Made by **[dip-playzzz](https://github.com/dip-playzzz)**, **TheRealBatu** & **MrPokeG**.

## License

AppleSkin is licensed under the [GNU General Public License v3.0](LICENSE).
