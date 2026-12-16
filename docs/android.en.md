# Install on Android

[Русский](android.md) · [Desktop installation](install.en.md) · [Home](../README.en.md)

Use an ARM64 phone or tablet with Android 9 or later and Vulkan support. The game uses the original textures.

1. Download the file ending in `android-arm64.apk` from the [latest release](https://github.com/mrartanis/silent-storm-remaster/releases/latest) and install it.
2. On your computer, find your installed copy of **Silent Storm 1.2**. In Gold Edition, use the base Silent Storm game.
3. Copy the game data to a folder on the device, for example `SilentStorm` in the internal storage root: `game.db`, `start.cfg`, `tree.mma`, `cfg`, `res`, and `scripts`. Use a USB cable, an SD card, or `adb`:

   ```sh
   adb shell mkdir -p /sdcard/SilentStorm
   adb push game.db start.cfg tree.mma cfg res scripts /sdcard/SilentStorm/
   ```

4. Open **Silent Storm** on the device. Tap **Allow file access** and enable access for Silent Storm. If the data is in another folder, tap **Choose folder** or enter the path. When the game data is found, tap **Play**.

Saves and settings are stored in the `user` subfolder of the data folder, so reinstalling or updating the app keeps them. For [multiplayer](multiplayer.en.md), copy `network-version.txt` from the desktop archive of the same release into the data folder.

## Controls

- Tap a target to select it. Press and hold on the map to open the context menu.
- During a video, cutscene, or dialogue, hold one finger down for two seconds to skip. The ring under your finger shows how long to keep holding.
- Drag with one finger to pan the camera. Pinch with two fingers to zoom, twist to rotate, or move both fingers up or down to tilt.
- Tap **ALT** to toggle ground item highlighting.
- Minimizing the game or turning off the screen updates the **Background autosave** slot.

[Android component licenses](../android/THIRD_PARTY.md)
