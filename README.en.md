# Silent Storm Remaster

[Русский](README.md) · English

A modern engine for **Silent Storm 1.2**, based on [Silent Storm Reconstruction](https://github.com/met-nikita/Silent-Storm-Reconstruction) and [Nival's original source code](https://github.com/nival/Silent-Storm).

## Installation and launch

1. You'll need a copy of **Silent Storm Gold Edition** purchased on Steam or GOG, with the base game's **1.2** data.
2. Download the launcher for your platform, extract the archive, and open the application. [Windows x64](https://github.com/mrartanis/silent-storm-remaster/releases/latest/download/silent-storm-launcher-windows-x64.zip) · [Linux x64](https://github.com/mrartanis/silent-storm-remaster/releases/latest/download/silent-storm-launcher-linux-x64.tar.gz) · [macOS ARM64](https://github.com/mrartanis/silent-storm-remaster/releases/latest/download/silent-storm-launcher-macos-arm64.zip)
3. Select the base Silent Storm folder, or click **Import GOG installer…** and select the full offline `setup_….exe`, keeping all accompanying `.bin` files beside it. The extractor is included in the launcher; no separate installation is needed.
4. Download the engine and the optional HD pack directly in the launcher. It handles installation automatically.
5. Click **Play**. You're magnificent.

## Features

- A 64-bit engine for Windows, Linux, macOS, and Android that reads the original game data.
- Widescreen support, scalable UI, vector fonts, and a modern renderer.
- HD textures on desktop and touch controls on Android.
- A [desktop launcher](docs/launcher.en.md) for installing and updating the engine and HD pack, with game data import from offline GOG installers.
- Two-player tactical matches with an option to [play against an LLM agent](docs/agent-play.en.md).
- Native playback of the original audio and cutscenes, plus a new implementation of facial animation.
- Inventory weapon comparisons against the character's active weapon; on Android, touch and hold to see the details.
- Configurable ×2, ×3 or ×4 speed for other turns in single-player turn-based play. Acceleration is off by default.
- A reference for current key bindings and numpad aliases on Mac.

These conveniences are based on ideas from [Gunnarguy's Silent-Storm-Mac](https://github.com/Gunnarguy/Silent-Storm-Mac), adapted for our engine. Configure them in **Settings → Gameplay → Convenience**; see the [guide](docs/install.en.md) for details.

| Original textures | HD textures |
| :---: | :---: |
| <a href="assets/screenshots/courtyard-original.webp"><img src="assets/screenshots/courtyard-original.webp" width="400" alt="Courtyard with original textures"></a> | <a href="assets/screenshots/courtyard-hd.webp"><img src="assets/screenshots/courtyard-hd.webp" width="400" alt="Courtyard with HD textures"></a> |

## Releases

- [Latest engine release](https://github.com/mrartanis/silent-storm-remaster/releases/latest) · Windows x64, Linux x64, macOS ARM64, Android ARM64.
- [All releases](https://github.com/mrartanis/silent-storm-remaster/releases) · The engine releases include the launcher. The HD pack is released separately.

## Tested hardware

| Platform | Device |
| --- | --- |
| Windows | PC with NVIDIA GeForce RTX 3070 Ti |
| macOS | Apple M1 Pro, M3 Pro, M4 Pro |
| Android | Xiaomi Redmi Note 12 4G NFC, Google Pixel 10 Pro |
| Linux | CachyOS, AMD Radeon RX 6700 XT, RADV driver |

<details>
<summary>Free resources the game needs</summary>

| | Android | Windows | Linux | macOS |
| --- | --- | --- | --- | --- |
| Graphics | Vulkan, Android 9+, ARM64 | Direct3D 11 | Vulkan | Metal, Apple silicon, macOS 15+ |
| Free RAM | 1.5–2 GB (shared with video memory) | ~1.5 GB | ~1.5 GB | ~2–2.5 GB (shared with video memory) |
| Video memory without HD | — | ~0.6–0.9 GB | ~0.6–0.9 GB | — |
| Disk space | ~2.5 GB of data + ~40 MB APK | ~2.5 GB of data + ~30 MB engine | ~2.5 GB of data + ~50 MB engine | ~2.5 GB of data + ~70 MB engine |
| HD pack | not supported | +2.3 GB archive, more once unpacked | +2.3 GB archive, more once unpacked | +2.3 GB archive, more once unpacked |

Android was measured on a Redmi Note 12 (Snapdragon 685) on the largest maps with High graphics. Desktop figures are estimated from a software Vulkan run at maximum quality without the HD pack. Memory use with the HD pack has not been measured.

</details>

## Tests

```sh
python3 tools/run-tests.py --quick                   # fast tests of the built engine
python3 tools/run-tests.py --game-dir <data copy>    # all tests, including those using the original data
```

See [Tests](docs/build.en.md#tests) in the build guide for details.

## Documentation

[Desktop installation and HD textures](docs/install.en.md) · [Android](docs/android.en.md) · [Multiplayer](docs/multiplayer.en.md) · [Build from source](docs/build.en.md) · [Publish releases](docs/releasing.en.md) · [License](LICENSE.md)
