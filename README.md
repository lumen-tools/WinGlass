# WinGlass

> **Unofficial fork.** WinGlass is based on [ShaderGlass](https://github.com/mausimus/ShaderGlass) 1.3.2 by mausimus, but it is **not** ShaderGlass and is not affiliated with, endorsed or supported by ShaderGlass or its author. Please report problems with WinGlass **only here** ([Issues](https://github.com/lumen-tools/WinGlass/issues)), never to ShaderGlass.

WinGlass is an overlay for running RetroArch (slang) shaders on top of the Windows desktop, a window or a capture device.

**Comes with [Lola Retro](https://github.com/zoran123456/lola-retro)** – a CRT shader that simulates the whole analog chain (console video encoder → cable → TV decoder → electron beam → phosphor mask → glass), with ready-made presets for every classic system and TV. Built in and precompiled, next to Retro Crisis and the full RetroArch library.

**Also comes with CRT Vibe** – a CRT look for modern, high-resolution games (phosphor mask, glow and a gently curved screen that keep the game sharp), from the ReShade presets by Vilithos, ported to slang. Use it at Pixel Size x1.

<p align="center">
  <img src="docs/images/crt-vibe.png" width="800" alt="CRT Vibe: before and after">
  <br>
  <sub>CRT Vibe (<code>slots-pixelart</code>) on a test picture: original on the left, with the shader on the right. This shows the shader's output, not the app's window.</sub>
</p>

Additions compared to ShaderGlass:

- **Bilinear Filter** (*Processing > Bilinear Filter*): when the captured image is scaled down to the shader input (*Pixel Size*), WinGlass averages the whole area of each source pixel (n×n bilinear taps, n = 2–8 depending on the scale) instead of reading a single point; at Pixel Size x1 there is nothing to scale down, so the menu item is greyed out. With an emulator that scales up without filtering, this gives a result close to "bilinear filtering in the emulator" and removes the mosaic pattern at non-integer pixel sizes. The shader chain itself is unchanged. With the toggle off, WinGlass processes the image like ShaderGlass 1.3.2. It is on by default (since 1.6.2). The setting is saved in each profile; profiles from before WinGlass 1.3.1 turn it on at Pixel Size above 1 and off at 1.
- **Custom Pixel Size** (*Input > Pixel Size > Custom...*): any pixel size from 1.00 to 20.00 with two decimals (e.g. 4.65; comma or dot). It is shown in the title bar and saved in profiles.
- **Lola Retro** (*Shader > Choose from Library...* > **RetroArch Library > lola-retro**, like *retro-crisis*): the [Lola Retro](https://github.com/zoran123456/lola-retro) presets by Zoki (MIT). Composite rainbow, dither blending, beam and phosphor mask – the whole CRT chain, not just scanlines.
  - **systems-curved** and **systems-flat:** one preset per system (NES, SNES, Mega Drive, PlayStation, N64, Saturn, Dreamcast, PS2, GameCube, Amiga, DOS PC, Arcade …) with the TV most people had for it. Start here.
  - **curved** and **flat:** the same by device (consumer TV on composite or SCART RGB, Trinitron, studio monitor, PC monitor, Amiga 1084S …).
  - **lite-…** and **super-lite-…** (e.g. *lite-systems-curved*): the same presets, about two and three times as fast, for laptops and weaker GPUs.
  - The folders have the same names as in Lola Retro, joined with "-" (*lite/systems/curved* becomes *lite-systems-curved*), because the shader browser shows two folder levels.
  - Set *Pixel Size* so that the image is scaled down to the game's original resolution (e.g. x4.5 for 240p on a 1080p screen), as with every CRT shader. For 16:9 and modern games, *pc-monitor-vga-extreme* stays sharp at a small Pixel Size; a TV preset at a small Pixel Size in fullscreen looks blurry on purpose (a composite TV cannot show that many pixels). The HDR presets of Lola Retro are not included: they write HDR10 themselves, and WinGlass outputs SDR, so they would look grey and flat.
- **CRT Vibe** (*Shader > Choose from Library...* > **RetroArch Library > crt-vibe**): the **CRT Vibe** presets by [Vilithos](https://www.youtube.com/watch?v=ImigqkNQC98), made for ReShade and ported to slang for WinGlass, DeckGlass and MacGlass (repo folder `crt-vibe/`). A CRT look for **modern games**: crt-royale's phosphor mask, halation and bloom, a gently curved screen, sharpening and soft glow – the game stays sharp and keeps its colors.
  - Set *Pixel Size* to **x1**: the presets work on the full picture, the mask is drawn on the screen's own pixels.
  - **grille**, **slots** and **shadow** are the three mask types (aperture grille, slot mask, shadow mask); **3d-modern**, **3d-retro**, **2d-modern** and **pixelart** say which kind of game a preset is tuned for; **notexture-any-game** fits any game.
  - Three effects of the originals could not be shipped because of their licenses (AmbientLight, dh_undither, KNN Denoise); CRT Vibe uses own replacements that were matched to them. Compared pixel by pixel with the original ReShade presets, the port differs on average by less than half a step of 255. Details in `crt-vibe/README.md`.
- **Extras** (*Shader > Choose from Library...* > **RetroArch Library > extras**, or search for the name): presets that come with WinGlass:
  - **FakeHDR:** a slang port of FakeHDR from [SweetFX](https://github.com/CeeJayDK/SweetFX) by CeeJay.dk (MIT). It mimics an HDR look – more depth and local contrast – without a depth buffer, for any game or app. It works at full resolution: set *Pixel Size* to **x1**. Sliders: Power, Radius 1, Radius 2 (stronger and brighter).
  - **MotionBlur:** a slang port of Motion Blur from [CShade](https://github.com/papadanku/cshade) by papadanku (BSD-3-Clause). It makes 30 or 60 fps look smoother without adding frames: it estimates the motion between two frames (optical flow) and blurs moving parts along their motion, like the exposure of a film camera. Best for camera pans in 3D games; set *Pixel Size* to **x1**. Sliders: intensity (0.5 = film camera), direction, optical flow level (higher = smoother), temporal smoothing, keep static areas sharp, and debug views of the motion.
    - Added for WinGlass, MacGlass and DeckGlass: HUD and text that do not move stay sharp, and a frame that is captured twice (game at 30 fps, screen at 60 Hz) keeps the blur instead of flickering. Small HUD boxes can still show slight ghosting at their edges.

Everything else works like ShaderGlass 1.3.2.

## Install

**Type:** **portable** Windows program, no installer (64-bit; Windows 10 2004 or newer, or Windows 11, is recommended). For the Mac there is [MacGlass](https://github.com/lumen-tools/MacGlass), for SteamOS [Decky Glass](https://github.com/lumen-tools/Decky-Glass).

1. Download `WinGlass-<version>-win-x64.zip` from [Releases](https://github.com/lumen-tools/WinGlass/releases/latest).
2. **Create a folder for it**, e.g. `C:\Tools\WinGlass`, and extract the ZIP into it: the files are not in a folder of their own inside the ZIP.
3. Run `WinGlass.exe`. If SmartScreen warns (the program is not signed): *More info → Run anyway*.

**What portable means here:**

- **Advantages:** no administrator rights, nothing is installed in Windows; you choose the folder, and to remove the program you delete it.
- **Disadvantages:** no Start menu entry and no entry in Windows *Settings → Apps*; the settings are not in the folder, so copying it to another PC does not take them along (save a profile and copy that).
- **Games:** WinGlass is a normal window that stays on top. Run games **windowed or borderless**: a game in true exclusive fullscreen covers it.

**Update:** close WinGlass and extract the new ZIP over the old files. Your settings are kept.

**Uninstall:** delete the folder. The settings are not in it; [Reset WinGlass](#reset-winglass) removes them.

WinGlass keeps its own settings (registry key `HKEY_CURRENT_USER\Software\WinGlass`) and its own default profile (`WinGlassDefault.sgp`), so it does not change the settings of an installed ShaderGlass.

## Basic use

1. **Input:** choose the desktop, a window or a capture device (*Input* menu).
2. **Pixel Size** (*Input > Pixel Size*): how many captured pixels make up one pixel of the shader input. For an emulator that shows a game at 4× choose x4; for other factors use *Custom...*.
3. **Shader:** *Shader > Choose from Library...*, or import your own `.slangp`/`.slang` with *Shader > Import custom...*.
4. **Bilinear Filter:** it is on by default (*Processing*). Turn bilinear filtering **off** in the emulator, otherwise the image is smoothed twice.
5. **Profiles** (*Processing > Save profile as... / Load profile...*) store input, pixel size, shader and parameters. Imported shaders are not kept in the shader list after a restart; a profile or *Shader > Recent imports* brings them back.

## Reset WinGlass

Windows keeps your settings even if you delete WinGlass and download it again. To make WinGlass start like the first time:

1. In WinGlass, click *Processing > Remove default profile*.
2. Close WinGlass.
3. Open *Command Prompt* from the Start menu, paste this line and press Enter. It only deletes the settings of WinGlass:

   ```
   reg delete "HKCU\Software\WinGlass" /f
   ```

Profiles you saved yourself with *Save profile as...* are kept.

**ShaderGlass** (the original) keeps its own settings, separate from WinGlass. To reset them, do the same in ShaderGlass (*Processing > Remove default profile*, then close it) and use this line instead:

```
reg delete "HKCU\Software\ShaderGlass" /f
```

## Building

Visual Studio 2022 (C++ desktop workload), open `ShaderGlass.sln` and build *Release | x64*. The output is `x64\Release\WinGlass.exe`.

Releases are built by GitHub Actions (`.github/workflows/release.yml`): raising `VERSION` on `main` builds `WinGlass.exe` and `WineCap.dll` (Linux capture library for Wine/Proton) and publishes `WinGlass-<version>-win-x64.zip`.

The Extras presets live in `Extras/`. The workflow *Generate Extras shaders* (`.github/workflows/gen-extras.yml`) precompiles them with ShaderGen into the built-in library on a branch.

The changes compared to ShaderGlass 1.3.2 are documented in [FORK_CHANGES.md](FORK_CHANGES.md). Source files that were changed carry a note at the top that they are not the original ShaderGlass source. Internal names (project, folder and class names such as `ShaderGlass.sln`, `ShaderGlass/`, `ShaderGlass::`) were kept to make it easier to compare with the original source.

## Credits and license

- **ShaderGlass** by mausimus and contributors, Copyright (C) 2021-2025 mausimus, GPL-3.0: WinGlass is a modified version of ShaderGlass 1.3.2. All original code, the user interface, WineCap and the shader library integration are his work.
- **RetroArch / libretro slang-shaders** ([libretro/slang-shaders](https://github.com/libretro/slang-shaders)): the bundled shaders, including Mega Bezel, licensed by their respective authors (see the original files). The shader library built into WinGlass was prepared and precompiled by mausimus for ShaderGlass and is included unchanged, except for the added *extras* category. WinGlass does not download anything; your own shaders are imported from disk.
- **[Retro Crisis GDV-NTSC](https://github.com/RetroCrisis/Retro-Crisis-GDV-NTSC)** (GPL-3.0) and the **[Sonkun](https://forums.libretro.com/t/new-sonkun-crt-guest-advanced-hd-presets-thread/39091)** presets: part of the built-in library (categories *retro-crisis* and *sonkun*), licensed by their authors.
- **CRT Vibe** presets by **Vilithos** (<https://www.youtube.com/watch?v=ImigqkNQC98>), ported to slang (unofficial, not affiliated with him), precompiled into the built-in library (*RetroArch Library > crt-vibe*). The port contains crt-royale-reshade by Alex Gunter / crt-royale by TroggleMonkey (GPL-2.0-or-later), LumaSharpen from SweetFX by CeeJay.dk (MIT), Dither and NeoBloom from FXShaders by Lucas Melo (MIT), Deband by Niklas Haas / JPulowski (MIT), Bessel_Bloom from Insane-Shaders by Lord of Lunacy (CC0) with parts of Kino/Bloom by Keijiro Takahashi (MIT), and own code (MIT); licenses in the release zip (`CRT-Vibe-*.txt`).
- **[Lola Retro](https://github.com/zoran123456/lola-retro)** by Zoki (MIT): precompiled into the built-in library (*RetroArch Library > lola-retro*, without the HDR presets); license in the release zip (`LICENSE-LolaRetro.txt`).
- **MotionBlur** (*RetroArch Library > extras*): from [CShade](https://github.com/papadanku/cshade) by papadanku, BSD-3-Clause, with a box downsample by Imagination Technologies (MIT) (`Extras/LICENSE-CShade.txt`, also in the release zip). Ported to slang for WinGlass.
- **FakeHDR** (*RetroArch Library > extras*): from [SweetFX](https://github.com/CeeJayDK/SweetFX) by Christian Cann Schuldt Jensen ~ CeeJay.dk, MIT license (`Extras/LICENSE-SweetFX.txt`, also in the release zip). Ported to slang for WinGlass.
- **glslang** and **SPIRV-Cross** (Khronos Group): shader compilation.
- **Windows capture helpers** in `ShaderGlass/Util` by Robert Mikhayelyan (MIT, see `ShaderGlass/Util/LICENSE`) and the **WIC texture loader / screen grab** code from Microsoft's DirectXTK (MIT) in `ShaderGlass/WIC`.

Modifications (C) 2026 lumen-tools. WinGlass was developed with the help of Claude (AI); the modifications are provided as-is, without warranty.

Licensed under the GNU General Public License v3.0, see [LICENSE](LICENSE).
