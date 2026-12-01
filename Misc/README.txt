WinGlass

WinGlass is an UNOFFICIAL fork of ShaderGlass 1.3.2 by mausimus.
It is not ShaderGlass and is not affiliated with or supported by mausimus.
Please report problems with WinGlass only at:
https://github.com/lumen-tools/WinGlass/issues

Changes compared to ShaderGlass 1.3.2:
- Lola Retro CRT shaders built in (Shader > Choose from Library... >
  RetroArch Library > lola-retro)
- CRT Vibe for modern games built in (RetroArch Library > crt-vibe;
  use Pixel Size x1)
- Processing > Bilinear Filter (saved in profiles)
- Input > Pixel Size > Custom...
- Extras: FakeHDR (Shader > Choose from Library... >
  RetroArch Library > extras, or search "FakeHDR"; use Pixel Size x1)
- Extras: MotionBlur, makes 30/60 fps look smoother (RetroArch Library >
  extras, or search "MotionBlur"; use Pixel Size x1)

Based on ShaderGlass, Copyright (C) 2021-2025 mausimus.
Modifications (C) 2026 lumen-tools, developed with the help of Claude (AI).
Licensed under the GNU General Public License v3.0 (see LICENSE).

Includes RetroArch/libretro shader library
https://github.com/libretro/slang-shaders
(with Mega Bezel, Retro Crisis GDV-NTSC and Sonkun presets,
licensed by their respective authors)

Lola Retro: by Zoki, MIT license (see LICENSE-LolaRetro.txt)
https://github.com/zoran123456/lola-retro

CRT Vibe: the ReShade presets by Vilithos, ported to slang (unofficial,
not affiliated with him): https://www.youtube.com/watch?v=ImigqkNQC98
Contains crt-royale-reshade by Alex Gunter / crt-royale by TroggleMonkey
(GPL-2.0-or-later), LumaSharpen (SweetFX, CeeJay.dk, MIT), Dither and
NeoBloom (FXShaders, Lucas Melo, MIT), Deband (Niklas Haas / JPulowski, MIT),
Bessel_Bloom (Insane-Shaders, Lord of Lunacy, CC0) with parts of Kino/Bloom
(Keijiro Takahashi, MIT) and own code (MIT); see the CRT-Vibe-*.txt files.

MotionBlur (Extras): from CShade by papadanku, BSD-3-Clause license, with a
box downsample by Imagination Technologies, MIT (see LICENSE-CShade-MotionBlur.txt)
https://github.com/papadanku/cshade

FakeHDR (Extras): from SweetFX by Christian Cann Schuldt Jensen ~ CeeJay.dk,
MIT license (see LICENSE-SweetFX-FakeHDR.txt)
https://github.com/CeeJayDK/SweetFX
