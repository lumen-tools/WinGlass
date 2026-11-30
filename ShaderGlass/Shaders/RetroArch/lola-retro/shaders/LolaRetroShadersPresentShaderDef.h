/*
WinGlass shader lola-retro/shaders / present imported from Lola Retro (lola-retro/shaders/present.slang):
https://github.com/zoran123456/lola-retro
See original file for full credits and usage license with excerpts below. 
This file is auto-generated, do not modify directly.

// Lola Retro - pass 7: linear light -> display, with a dither against banding.
// Lola Retro - shared parameters, uniforms and helpers for every pass.
//
// The chain simulates the whole analog path:
//   console encoder -> cable -> TV decoder -> electron beam -> phosphor mask -> glass.
// Console timing (pixel clock, subcarrier cycles per line) decides how composite
// artefacts look, so it is part of the model.
// Dither blend (RGB and S-Video, off by default): composite blended 1-pixel dither
// patterns into new colours or transparency; on RGB they stay visible as stripes.
// The blend finds the part of the picture that alternates from one console pixel to
// the next (a Gaussian window of 1.25 pixels with alternating signs, a narrow notch at
// half the pixel clock) and takes it out. Flat areas, gradients and wider detail are
// left alone. How much: Dither blend, or with Dither blend auto what composite would take
// (ditherBlend, below getTiming). Weights for offsets 0..4 and the normalisation 4 * (w1 + w3):
// RF: the echo (multipath ghost) added by the antenna path
// TV show (cable 4): the game seen on a TV programme. The console's RGB goes into the studio,
// where a frame synchronizer turns its 240p/288p frames into a standard interlaced picture
// (each console frame becomes one field, the next one lands half a line lower; the CRT pass
// draws every console line in both fields), onto Betacam SP tape (LR_TAPE copies), through
// the station's colour encoder and the transmitter, and from a roof antenna into an ordinary
// TV, which decodes it like composite. Bandwidths in MHz at -3 dB.
// Sony BVW-75P: Y 5.5 MHz -3 dB, colour 1.5 MHz -1.5 dB (about 2.1 MHz at -3 dB);
// ITU-R BT.470: PAL U and V less than 3 dB down at 1.3 MHz. The transmitter's 5 MHz limit
// (PAL B/G) and the receiving TV's IF filter: the same IF filter as on RF (IF_PAL, IF_NTSC in decode.inc).
// Echo on the antenna path: x = strength, y = delay in microseconds
// The console's TV standard from the core's frame rate (OriginalFPS, docs/sources/core-frame-rates.md).
// Every 50 Hz system reports 49.7 to 50.2 frames a second, every 60 Hz one 54.7 or more (the consoles
// 59.2 to 60.1), so below 52 is PAL whatever the line count: most PAL SNES games and the Mega Drive's
// 224-line mode have 224 lines. Exactly 60 says nothing: the image viewer, Play! (PAL games too) and
// FinalBurn Neo's default report it whatever the content, and the cores that report it for NTSC
// (PicoDrive, Mupen64Plus-Next) send at most 240 lines a field, which the line count takes as NTSC
// too. Returns 1 PAL, 0 NTSC, -1 when the rate is missing (RetroArch before 1.20, the Amiberry and
// 86Box ports) or says nothing: then the line count decides (getTiming).
// The console from the core's frame rate, where the rate names it and the frame's size does not
// (docs/sources/core-frame-rates.md). A frame of 263 lines of 227.5 subcarrier cycles comes 59.82 to
// 59.83 times a second: the PlayStation (SwanStation 59.8173, Beetle PSX 59.826), the PC Engine (59.82,
// 59.8261), the Saturn (59.8265) and the Dreamcast in 240p (59.8266), all Console timing 4. No console
// on another row reports a rate from 59.80 to 59.84: the Mega Drive 59.92, the NES and SNES 60.10,
// FinalBurn Neo's arcade boards 59.63 and less (the Amiga's 59.8261, with PUAE's refresh option, is
// found by its frame size before this is asked). A PAL PlayStation reports 49.7468 (SwanStation) or
// 49.761 (Beetle PSX); the nearest others are the PAL Mega Drive's 49.7014 and the Saturn's and the
// Amiga's 49.92.
// x: 1 for the NTSC consoles of that kind, y: 1 for a PAL PlayStation. Both 0 where the rate is
// missing (RetroArch before 1.20, the ports) or says nothing (PCSX ReARMed reports 60 and 50).
// TV show: how the programme's lines map to the console's. x: raster lines per console line
// (2 for a 240p/288p console, whose line is drawn in both fields), y: console lines per
// programme line (1 unless the studio's standards converter scaled the picture to the other
// TV standard), z: the console line of programme line 0 (a shorter frame sits in the middle),
// w: the programme's lines (one field for a 240p/288p console, the whole frame for an
// interlaced one). lines: the console's native lines.
// the console's own standard by the same rule as TV standard auto (getTiming): the frame rate
// where it says, otherwise the line count
// (lines of an upscaled frame can be a hair off a whole number: a margin)
// The TV presets run the encoder and decoder at a fixed 1280 samples per line (about 27 MHz,
// 4 per pixel of a 320-wide console), whatever the frame's width: the signal needs no more,
// and an upscaled frame (internal resolution) then costs no more than a native one. A frame
// wider than that is averaged down to it in the native pass. (The PC and Amiga presets keep
// 4 samples per frame pixel: their beam reads every pixel exactly.)
// The tv-show-broadcast preset has one more pass (show-lines.slang) that makes one beam row
// per programme line, so the CRT pass does not interpolate at every screen pixel. Its output
// is this many rows high: more than any programme has, and a height the beam pass of the other
// presets never has, so the CRT pass can tell which rows it gets.
// ---------------------------------------------------------------------------
// Console timing
// ---------------------------------------------------------------------------
// Console ids: 1 SNES/NES, 2 Mega Drive H40, 3 Mega Drive H32 and Master System, 4 PlayStation,
// 5 PlayStation 2, 6 Amiga, 7 PC VGA (also the PC-98's 640x400), 8 Arcade 15 kHz, 9 Arcade 24 kHz,
// 10 Sharp X68000 on its own monitor, 11 the same with 256-line frames at 15 kHz (see x68Raster),
// 12 Arcade 31 kHz (Naomi, Atomiswave: 640x480, every line once, see upscaleOf).
// Other systems use the id with their timing (PC Engine, Saturn, N64: 4).
// A PAL PlayStation, by its frame rate, before the sizes below: its games often have 256 lines
// (512 interlaced), which is the Amiga's count. Interlaced too: getTiming gives it standard fields.
// 640x400 is VGA's 400 lines and the PC-98's: on a computer monitor the same picture
// PUAE's default frames: the whole overscan area, 360, 720 or 1440 wide (PAL 287 or 574 rows, NTSC 242 or 484)
// 263 lines of 227.5 cycles, by the frame rate, whatever the frame's size: a PlayStation frame of
// 224 lines is not a Mega Drive's, and a 256-wide one not a SNES's. Final Fantasy VIII's 640x448
// screens at 2x internal resolution arrive as 1280x896, which is read as 320x224 at 4x: its white
// text showed the Mega Drive's standing rainbow (forum post 60, docs/sources/core-frame-rates.md)
// 192 lines: the Master System (and MSX, ColecoVision), 228 cycles per line like the Mega Drive
// a: pixel clock NTSC, pixel clock PAL (MHz), nominal width, scan mode (0 TV, 1 VGA, 2 fill,
//    3 the X68000's monitor: 15 and 31 kHz on one tube, see x68Raster)
// b: subcarrier phase step per line (NTSC, PAL), per field (NTSC, PAL)
// c: x = 1 when the PAL line count per field is odd (V-switch flips every field)
// Arcade 31 kHz: the Naomi's and the Dreamcast's VGA mode, 640 pixels at 27 MHz (Flycast, spg.cpp:
// PIXEL_CLOCK, not halved in the VGA mode), on a monitor's raster like VGA's (every line once)
// TV timings (and auto): everything but the Amiga, VGA, 24 kHz arcade and X68000 (6, 7, 9, 10, 11)
// The Sharp X68000 on its own monitor (Console timing 10 and 11): the CZ-600D and its family took
// 15, 24 and 31 kHz on one tube, and Sharp's manuals (CZ-605D/613D, CZ-614D) give one picture size,
// 278 x 209 mm, for all of them: 240 active lines at 15 kHz (52.69 us of each line), 400 at 24 kHz,
// 512 at 31 kHz (22.08 us). px68k sends the CRTC's display window, no borders (TextDotX x TextDotY),
// so the frame's rows tell the mode (docs/sources/x68000-video.md):
// - up to 240 rows: 15 kHz, one raster per row, in the 240 lines of the picture: the gaps show;
// - 241-300 rows: 31 kHz with every line scanned twice (512 rasters, no gaps), the X68000's usual
//   game mode (256x256, 512x256). Console timing 11 takes them as 15 kHz instead, for the games
//   with a 256-line window at 15 kHz: the frame alone cannot tell (only the frame rate, 55 or 61 Hz);
// - more: every row is a raster, filling the height: 512 lines at 31 kHz (768x512, the Human68k
//   prompt), both fields of 15 kHz interlace (512x480), 24 kHz modes (400 lines).
// Returns x: rasters per row, y: rasters across the picture height, z: active line time (us).
// Internal resolution: an upscaled frame (more than 576 lines, or a console set by hand
// whose native mode is smaller) is read as k x k blocks of one native pixel.
// The frame's size cannot tell a console's own 480i from a 240-line game at 2x: both are 480
// lines. Frames over 300 lines 1 says it is always the console's 480i/576i, on every TV timing:
// the 480-line base of the PlayStation 2 (Console timing 5). For cores that never upscale
// (Beetle Saturn sends its 480i as 640x448 or 704x480) and cores at 1x. An upscaled interlaced
// frame is still found: 960 lines are 480i at 2x, 1152 lines 576i at 2x. 0 keeps the guess below.
// 2 (the computer monitor, see getTiming) finds the native lines the same way.
// More than one k can fit: 1440 lines are 240 lines at 6x and 288 at 5x, 1120 lines 224 at 5x
// and 280 at 4x. A k that gives a standard height wins: 240 or 224 lines for NTSC, 288 or 256
// for PAL (twice that in the 480i class), NTSC first unless TV standard is set to PAL or, on auto,
// the frame rate says PAL (rateStandard). Without one, the smallest k that fits
// (docs/sources/internal-resolution.md).
// Returns k (1 for native frames).
// Arcade 31 kHz: the board's picture is always 640x480 (Naomi, Atomiswave), so a frame of a
// whole multiple of 480 lines is that picture at a higher internal resolution. Any other height
// (Flycast's 960x720, 1440x1080) is drawn line for line, as it comes.
// 480i class: PS2 by hand, or any TV timing with Frames over 300 lines 1 or 2; otherwise 240p class
// the standard heights, the preferred one first
// whole lines: rounded and multiplied back, as a division can land a hair off a whole number
// the computer monitor takes any other frame as it is: 1024x768 is a computer's own mode
// Frames over 300 lines 2: a frame with more than 300 native lines on a TV timing is drawn
// as if the user had switched to a separate computer monitor, as people did (an Atari ST
// owner had a high-res monitor for the desktop and a TV for games). That monitor is the PC
// monitor model: VGA timing (scan mode 1: every line once, filling the height), the tube in
// mm from the Monitor values, RGB, sRGB phosphors and a dot mask (phosphorSet, maskType),
// whatever the preset's cable and timing; frames of 300 lines or fewer keep the preset.
// A compromise: one screen stands in for two and switches by itself, and the rest of the
// preset (the glass and its curvature, overscan, convergence, white point, the TV's knobs)
// stays as it is. Passes read the cable from here (t.cable), never from Cable directly.
// the core's frame rate where it says (rateStandard), otherwise the line count: an Amiga
// NTSC frame with its overscan border has up to 243 lines, a PAL one 256 or more
// full source width: a wider (upscaled) line still takes the same time
// Amiga: the width tells lores, hires or superhires. Emulators often send the whole
// overscan area (PUAE and Amiberry: 720 wide in hires), so a wider frame is a longer
// line at the same pixel clock, not faster pixels.
// SVGA modes run faster lines: VESA 75 Hz clocks (800x600 49.5 MHz, 1024x768 78.75 MHz)
// the computer monitor: an upscaled frame runs at its native mode's clock (k pixels per pixel)
// X68000: the window's pixels across the mode's active line time
// TV show: the station's encoder makes the subcarrier of a standard interlaced broadcast,
// so its rhythm is the standard's (the PlayStation 2 row), not the console's
// PlayStation, Saturn and N64 in 480i/576i: 525 (625) lines per frame, as the standard, not
// twice their 263 (314) progressive lines: psx-spx gives 262.5 lines per NTSC field and 312.5
// per PAL field, n64brew 525 half-lines (VI_V_TOTAL 524), Mednafen's Saturn alternates fields
// of 263 and 262 lines. With 227.5 (283.75) cycles per line the phase then moves 3/4 (7/8) of
// a cycle per field, as on the PlayStation 2.
// 24 is a multiple of every field cycle above (1, 2, 3, 4, 8), so the phase never drifts
// NES and SNES (NTSC, not interlaced): 1364 master clocks per line, 227 1/3 cycles, so a
// 262-line frame moves the phase by 1/3 cycle. But every other frame is 4 clocks short (the
// NES skips a dot, the SNES shortens one line), which moves it by 2/3 instead, so the phase
// only alternates between two values, 2/3 cycle apart: the dots jitter instead of crawling.
// (A 3-frame crawl only happens in the few NES games that blank the start of the frame.)
// The gain of a Gaussian low-pass with -3 dB at fc (MHz) at frequency f (MHz), the filters of the
// encoder and decoder: exp(-2 pi^2 (0.1325 / fc)^2 f^2)
// How much Dither blend takes out of a 1-pixel pattern (the part that alternates from one console
// pixel to the next, at half the pixel clock): x of its luma, y of its colour. Dither blend sets both.
// Dither blend auto takes what composite would have taken (docs/sources/dither-blend.md): the luma
// share from the filters of the composite path at that frequency, the console's luma trap
// (encode.inc) and the TV's luma filter with Sharpness and its trap or comb filter (decode.inc),
// against the path in use (cable 3 RGB: the video amplifier; 2 S-Video: its luma filter), so the
// pattern keeps the contrast it would have had on composite. Composite took all of its colour (the
// chroma band is 0.6 to 0.8 MHz wide, the pattern 2.5 MHz or more), so the colour share is 1; S-Video's
// own chroma filters already take it. Auto works on 15 kHz TV timings, the consoles and the Amiga,
// which reached most players through composite; arcade boards (RGB monitors) and computer monitors
// keep Dither blend as set. It follows the mode (a Mega Drive game switching between 256 and 320
// pixels), the TV standard (t.pal) and the composite settings, and only knows 1-pixel patterns.
// composite as decode.inc decodes it: the comb filter (NTSC, lines half a cycle apart) or the trap
// Frame pixels and rows per console pixel and line, for effects sized on the glass (glow,
// misconvergence). Only the Amiga needs it: its emulators send hires frames (2 pixels per lores
// pixel) and draw every line twice or weave two fields. Other consoles keep (1, 1).
// y is a source row; rows of one upscaled block belong to the same native line. The row's centre
// is divided: for the first row of a line y / k is a whole number, and a GPU's division can land
// a hair under it (AMD at 3x), which would put the row in the line before.
// Subcarrier phase at time tUs (microseconds from the start of the active line) on line y,
// off cycles later in the frame sequence (see steadyFrames)
// PAL alternates the sign of V on every line; vsw: the V-switch offset of the frame
// No flicker: the frames the eye blends together.
// Most consoles shift the colour subcarrier from one frame to the next (a 2-frame cycle on the
// PlayStation, up to 8 in PAL), so the cross-colour and the dots along coloured edges move. At
// 50 or 60 frames a second the eye sees their average, in which they largely cancel. A single
// frozen frame would show all of them at full strength, more than anyone ever saw. So with No
// flicker on, the encoder makes the signal for two or three frames of the cycle and the decoder
// averages what they show: the three frames of a 3-frame cycle, otherwise the first frame and
// the one half a subcarrier cycle on (every 2, 4 and 8-frame cycle reaches it), which cancels the
// same artefacts. The NES and SNES alternate between two phases 2/3 cycle apart: their average
// only halves the artefacts, as on the real console. With No flicker off, one frame: the moving
// original.
// Returns the number of frames (1 to 3); off: their phase offsets (cycles), vsw: their PAL
// V-switch offsets.
// no phase change, but a PAL V-switch that flips every frame (odd line count per field)
// ---------------------------------------------------------------------------
// Monitor in millimetres: PC monitors (31 kHz modes) and the X68000's monitor always, and 15 kHz
// monitors such as the Commodore 1084S when "15 kHz monitor in mm" is on. The tube is described
// like on its spec sheet (size, mask pitch, beam spot on dark and on white), so every video mode
// follows from the same tube: 320x200 doubled to 400 lines or 1024x768 on a PC monitor, PAL or
// NTSC on the 1084S (NTSC lines sit further apart, so they show more), 240 lines at 15 kHz with
// clear gaps and 512 nearly merged at 31 kHz on the X68000's.
// Typical mid-90s 15-inch PC monitor: 13.8-14 inch viewable, 0.28 mm dot pitch, a spot of
// about 0.45 mm on white (sharp at 800x600, soft at 1024x768), dynamic focus keeping the
// corners below 1.5 x the centre spot.
// ---------------------------------------------------------------------------
// the tube is described in mm
// The mask: the preset's, or on the computer monitor (Frames over 300 lines 2) the PC monitor's
// dot mask, at its pitch in mm (Dot pitch); a mask turned off (0) stays off
// Viewable tube face in mm: one inch less than the nominal size, 4:3
// The share of the scan that shows on the tube, across and down: less than 1 when overscan is
// positive (the picture runs past the edges), more when it is negative (a black border).
// Overscan sets both; Overscan height is added to it for the height alone.
// The full scan (active line x active lines) in mm: smaller than the tube face when
// overscan is negative (black border), larger when it is positive
// The spot grows toward the corners (deflection defocus); c is the position on the tube, -1..1
// Share of the active line that the source covers. A 15 kHz monitor in mm shows the whole
// active line (52.6 us NTSC, 52 us PAL), so a 320-pixel Amiga line (45 us) leaves side
// borders, like the real 1084S. PC monitors and the TV model fill the width.
// Standard normal density and cumulative distribution
// (erf after Abramowitz & Stegun 7.1.26, error below 1.5e-7)
// ---------------------------------------------------------------------------
// Colour of the TV: its chroma decoder and its phosphors
// ---------------------------------------------------------------------------
// Chroma decoder: 1 = by the standard. American and Japanese TVs demodulated R-Y and G-Y
// on shifted axes with their own gains ("red push", warmer skin tones). PAL TVs, broadcast
// monitors and RGB inputs use the standard axes. A TV show reaches the TV as composite.
// R, G, B from Y and the demodulated U, V (U = 0.492 (B-Y), V = 0.877 (R-Y)).
// Consumer axes and gains from the Sony CXA2025AS datasheet, relative to B-Y:
// US mode R-Y 112 deg x0.83, G-Y 252 deg x0.30; Japanese mode R-Y 95 deg x0.78, G-Y 240 deg x0.30.
// Phosphors: 1 sRGB / Rec.709, 2 SMPTE-C (NTSC sets), 3 EBU (PAL sets, broadcast monitors),
// 4 Japanese P22 (Sony Trinitron and Japanese sets, arcade monitors).
// Linear phosphor RGB -> linear Rec.709 RGB, white (D65) kept. Primaries (x, y):
// SMPTE-C R .630 .340 G .310 .595 B .155 .070; EBU R .640 .330 G .290 .600 B .150 .060;
// Japanese P22 R .625 .350 G .280 .605 B .152 .062 (Sony KV-20M20 and others, via Dogway's grade).
// Dither to the 8-bit output in linear light: each channel takes the code just below or just
// above its value, the upper one with the chance that makes their average in linear light the
// value itself (noise added to the gamma-encoded value would brighten dark gradients a little).
// The noise is interleaved gradient noise: high frequency, no clumps, the same for the three
// channels so it adds no colour noise. The lite presets do the same at the end of crt.inc
// (LR_PRESENT): keep the two the same.

*/

#pragma once

namespace RetroArchLolaRetroShadersPresentShaderDefs
{
static const BYTE sVertexByteCode[] =
{
68,88,66,67,149,61,
31,233,231,14,136,122,
194,58,50,27,158,113,
35,154,1,0,0,0,
96,18,0,0,5,0,
0,0,52,0,0,0,
16,16,0,0,92,16,
0,0,180,16,0,0,
196,17,0,0,82,68,
69,70,212,15,0,0,
1,0,0,0,96,0,
0,0,1,0,0,0,
60,0,0,0,0,5,
254,255,0,129,0,0,
170,15,0,0,82,68,
49,49,60,0,0,0,
24,0,0,0,32,0,
0,0,40,0,0,0,
36,0,0,0,12,0,
0,0,0,0,0,0,
92,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
1,0,0,0,1,0,
0,0,85,66,79,0,
92,0,0,0,66,0,
0,0,120,0,0,0,
80,1,0,0,0,0,
0,0,0,0,0,0,
200,10,0,0,0,0,
0,0,64,0,0,0,
2,0,0,0,220,10,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,0,11,
0,0,64,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,60,11,0,0,
68,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
78,11,0,0,72,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,93,11,
0,0,76,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,109,11,0,0,
80,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
127,11,0,0,84,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,143,11,
0,0,88,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,158,11,0,0,
92,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
174,11,0,0,96,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,191,11,
0,0,100,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,213,11,0,0,
104,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
229,11,0,0,108,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,243,11,
0,0,112,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,2,12,0,0,
116,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
18,12,0,0,120,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,35,12,
0,0,124,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,54,12,0,0,
128,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
70,12,0,0,132,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,87,12,
0,0,136,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,106,12,0,0,
140,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
121,12,0,0,144,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,137,12,
0,0,148,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,156,12,0,0,
152,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
173,12,0,0,156,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,190,12,
0,0,160,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,207,12,0,0,
164,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
223,12,0,0,168,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,241,12,
0,0,172,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,0,13,0,0,
176,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
17,13,0,0,180,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,36,13,
0,0,184,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,56,13,0,0,
188,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
75,13,0,0,192,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,97,13,
0,0,196,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,115,13,0,0,
200,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
132,13,0,0,204,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,148,13,
0,0,208,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,163,13,0,0,
212,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
183,13,0,0,216,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,200,13,
0,0,220,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,217,13,0,0,
224,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
232,13,0,0,228,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,249,13,
0,0,232,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,8,14,0,0,
236,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
28,14,0,0,240,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,47,14,
0,0,244,0,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,66,14,0,0,
248,0,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
87,14,0,0,252,0,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,102,14,
0,0,0,1,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,118,14,0,0,
4,1,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
134,14,0,0,8,1,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,152,14,
0,0,12,1,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,170,14,0,0,
16,1,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
187,14,0,0,20,1,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,206,14,
0,0,24,1,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,226,14,0,0,
28,1,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
248,14,0,0,32,1,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,14,15,
0,0,36,1,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,36,15,0,0,
40,1,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
57,15,0,0,44,1,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,76,15,
0,0,48,1,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,98,15,0,0,
52,1,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
117,15,0,0,56,1,
0,0,4,0,0,0,
0,0,0,0,24,11,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,132,15,
0,0,60,1,0,0,
4,0,0,0,0,0,
0,0,24,11,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,148,15,0,0,
64,1,0,0,4,0,
0,0,0,0,0,0,
24,11,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
103,108,111,98,97,108,
95,77,86,80,0,102,
108,111,97,116,52,120,
52,0,2,0,3,0,
4,0,4,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,211,10,
0,0,103,108,111,98,
97,108,95,76,82,95,
72,68,82,95,83,82,
67,0,102,108,111,97,
116,0,0,0,3,0,
1,0,1,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,18,11,
0,0,103,108,111,98,
97,108,95,76,82,95,
67,79,78,83,79,76,
69,0,103,108,111,98,
97,108,95,76,82,95,
78,79,82,77,0,103,
108,111,98,97,108,95,
76,82,95,72,73,82,
69,83,0,103,108,111,
98,97,108,95,76,82,
95,72,68,82,95,83,
73,71,0,103,108,111,
98,97,108,95,76,82,
95,67,65,66,76,69,
0,103,108,111,98,97,
108,95,76,82,95,67,
79,77,66,0,103,108,
111,98,97,108,95,76,
82,95,89,84,82,65,
80,0,103,108,111,98,
97,108,95,76,82,95,
68,66,76,69,78,68,
0,103,108,111,98,97,
108,95,76,82,95,68,
66,76,69,78,68,95,
65,85,84,79,0,103,
108,111,98,97,108,95,
76,82,95,83,72,65,
82,80,0,103,108,111,
98,97,108,95,76,82,
95,83,65,84,0,103,
108,111,98,97,108,95,
76,82,95,84,73,78,
84,0,103,108,111,98,
97,108,95,76,82,95,
68,69,77,79,68,0,
103,108,111,98,97,108,
95,76,82,95,66,82,
73,71,72,84,0,103,
108,111,98,97,108,95,
76,82,95,67,79,78,
84,82,65,83,84,0,
103,108,111,98,97,108,
95,76,82,95,78,79,
73,83,69,0,103,108,
111,98,97,108,95,76,
82,95,83,84,69,65,
68,89,0,103,108,111,
98,97,108,95,76,82,
95,72,68,82,95,83,
72,79,87,0,103,108,
111,98,97,108,95,76,
82,95,84,65,80,69,
0,103,108,111,98,97,
108,95,76,82,95,71,
72,79,83,84,0,103,
108,111,98,97,108,95,
76,82,95,72,68,82,
95,66,69,65,77,0,
103,108,111,98,97,108,
95,76,82,95,83,73,
71,95,76,79,0,103,
108,111,98,97,108,95,
76,82,95,83,73,71,
95,72,73,0,103,108,
111,98,97,108,95,76,
82,95,72,70,79,67,
85,83,0,103,108,111,
98,97,108,95,76,82,
95,71,65,77,77,65,
0,103,108,111,98,97,
108,95,76,82,95,80,
69,82,83,73,83,84,
0,103,108,111,98,97,
108,95,76,82,95,67,
79,78,86,0,103,108,
111,98,97,108,95,76,
82,95,83,77,79,79,
84,72,0,103,108,111,
98,97,108,95,76,82,
95,72,68,82,95,77,
65,83,75,0,103,108,
111,98,97,108,95,76,
82,95,77,65,83,75,
95,84,89,80,69,0,
103,108,111,98,97,108,
95,76,82,95,77,65,
83,75,95,83,84,82,
0,103,108,111,98,97,
108,95,76,82,95,77,
65,83,75,95,84,82,
73,65,68,83,0,103,
108,111,98,97,108,95,
76,82,95,77,65,83,
75,95,80,88,0,103,
108,111,98,97,108,95,
76,82,95,68,65,77,
80,69,82,0,103,108,
111,98,97,108,95,76,
82,95,87,72,73,84,
69,0,103,108,111,98,
97,108,95,76,82,95,
80,72,79,83,0,103,
108,111,98,97,108,95,
76,82,95,72,68,82,
95,71,76,65,83,83,
0,103,108,111,98,97,
108,95,76,82,95,67,
85,82,86,95,88,0,
103,108,111,98,97,108,
95,76,82,95,67,85,
82,86,95,89,0,103,
108,111,98,97,108,95,
76,82,95,66,69,78,
68,0,103,108,111,98,
97,108,95,76,82,95,
67,79,82,78,69,82,
0,103,108,111,98,97,
108,95,76,82,95,71,
76,79,87,0,103,108,
111,98,97,108,95,76,
82,95,71,76,79,87,
95,83,73,90,69,0,
103,108,111,98,97,108,
95,76,82,95,86,73,
71,78,69,84,84,69,
0,103,108,111,98,97,
108,95,76,82,95,79,
86,69,82,83,67,65,
78,0,103,108,111,98,
97,108,95,76,82,95,
79,86,69,82,83,67,
65,78,95,86,0,103,
108,111,98,97,108,95,
76,82,95,70,73,76,
76,0,103,108,111,98,
97,108,95,76,82,95,
76,73,78,95,88,0,
103,108,111,98,97,108,
95,76,82,95,76,73,
78,95,89,0,103,108,
111,98,97,108,95,76,
82,95,82,69,70,76,
69,67,84,0,103,108,
111,98,97,108,95,76,
82,95,72,68,82,95,
77,79,78,0,103,108,
111,98,97,108,95,76,
82,95,77,79,78,95,
77,77,0,103,108,111,
98,97,108,95,76,82,
95,77,79,78,95,83,
73,90,69,0,103,108,
111,98,97,108,95,76,
82,95,77,79,78,95,
80,73,84,67,72,0,
103,108,111,98,97,108,
95,76,82,95,77,79,
78,95,80,73,84,67,
72,95,86,0,103,108,
111,98,97,108,95,76,
82,95,77,79,78,95,
83,80,79,84,95,76,
79,0,103,108,111,98,
97,108,95,76,82,95,
77,79,78,95,83,80,
79,84,95,72,73,0,
103,108,111,98,97,108,
95,76,82,95,77,79,
78,95,67,79,82,78,
69,82,0,103,108,111,
98,97,108,95,76,82,
95,83,67,82,69,69,
78,95,72,0,103,108,
111,98,97,108,95,76,
82,95,83,67,82,69,
69,78,95,85,78,73,
84,0,103,108,111,98,
97,108,95,76,82,95,
66,65,67,75,68,82,
79,80,0,103,108,111,
98,97,108,95,76,82,
95,82,79,79,77,0,
103,108,111,98,97,108,
95,76,82,95,83,80,
73,76,76,0,103,108,
111,98,97,108,95,76,
82,95,83,67,69,78,
69,95,83,80,69,69,
68,0,77,105,99,114,
111,115,111,102,116,32,
40,82,41,32,72,76,
83,76,32,83,104,97,
100,101,114,32,67,111,
109,112,105,108,101,114,
32,49,48,46,49,0,
171,171,73,83,71,78,
68,0,0,0,2,0,
0,0,8,0,0,0,
56,0,0,0,0,0,
0,0,0,0,0,0,
3,0,0,0,0,0,
0,0,15,15,0,0,
56,0,0,0,1,0,
0,0,0,0,0,0,
3,0,0,0,1,0,
0,0,3,3,0,0,
84,69,88,67,79,79,
82,68,0,171,171,171,
79,83,71,78,80,0,
0,0,2,0,0,0,
8,0,0,0,56,0,
0,0,0,0,0,0,
0,0,0,0,3,0,
0,0,0,0,0,0,
3,12,0,0,65,0,
0,0,0,0,0,0,
1,0,0,0,3,0,
0,0,1,0,0,0,
15,0,0,0,84,69,
88,67,79,79,82,68,
0,83,86,95,80,111,
115,105,116,105,111,110,
0,171,171,171,83,72,
69,88,8,1,0,0,
80,0,1,0,66,0,
0,0,106,8,0,1,
89,0,0,4,70,142,
32,0,0,0,0,0,
4,0,0,0,95,0,
0,3,242,16,16,0,
0,0,0,0,95,0,
0,3,50,16,16,0,
1,0,0,0,101,0,
0,3,50,32,16,0,
0,0,0,0,103,0,
0,4,242,32,16,0,
1,0,0,0,1,0,
0,0,104,0,0,2,
1,0,0,0,54,0,
0,5,50,32,16,0,
0,0,0,0,70,16,
16,0,1,0,0,0,
56,0,0,8,242,0,
16,0,0,0,0,0,
86,21,16,0,0,0,
0,0,70,142,32,0,
0,0,0,0,1,0,
0,0,50,0,0,10,
242,0,16,0,0,0,
0,0,6,16,16,0,
0,0,0,0,70,142,
32,0,0,0,0,0,
0,0,0,0,70,14,
16,0,0,0,0,0,
50,0,0,10,242,0,
16,0,0,0,0,0,
166,26,16,0,0,0,
0,0,70,142,32,0,
0,0,0,0,2,0,
0,0,70,14,16,0,
0,0,0,0,50,0,
0,10,242,32,16,0,
1,0,0,0,246,31,
16,0,0,0,0,0,
70,142,32,0,0,0,
0,0,3,0,0,0,
70,14,16,0,0,0,
0,0,62,0,0,1,
83,84,65,84,148,0,
0,0,6,0,0,0,
1,0,0,0,0,0,
0,0,4,0,0,0,
4,0,0,0,0,0,
0,0,0,0,0,0,
1,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
1,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0
};


static const BYTE sFragmentByteCode[] =
{
68,88,66,67,198,143,
81,42,202,32,193,100,
94,135,254,182,91,69,
236,173,1,0,0,0,
140,7,0,0,5,0,
0,0,52,0,0,0,
120,2,0,0,172,2,
0,0,224,2,0,0,
240,6,0,0,82,68,
69,70,60,2,0,0,
1,0,0,0,184,0,
0,0,3,0,0,0,
60,0,0,0,0,5,
255,255,0,129,0,0,
20,2,0,0,82,68,
49,49,60,0,0,0,
24,0,0,0,32,0,
0,0,40,0,0,0,
36,0,0,0,12,0,
0,0,0,0,0,0,
156,0,0,0,3,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,2,0,0,0,
1,0,0,0,1,0,
0,0,172,0,0,0,
2,0,0,0,5,0,
0,0,4,0,0,0,
255,255,255,255,2,0,
0,0,1,0,0,0,
13,0,0,0,179,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
1,0,0,0,1,0,
0,0,0,0,0,0,
95,83,111,117,114,99,
101,95,115,97,109,112,
108,101,114,0,83,111,
117,114,99,101,0,80,
117,115,104,0,179,0,
0,0,4,0,0,0,
208,0,0,0,64,0,
0,0,0,0,0,0,
0,0,0,0,112,1,
0,0,0,0,0,0,
16,0,0,0,0,0,
0,0,140,1,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,176,1,0,0,
16,0,0,0,16,0,
0,0,0,0,0,0,
140,1,0,0,0,0,
0,0,255,255,255,255,
0,0,0,0,255,255,
255,255,0,0,0,0,
196,1,0,0,32,0,
0,0,16,0,0,0,
2,0,0,0,140,1,
0,0,0,0,0,0,
255,255,255,255,0,0,
0,0,255,255,255,255,
0,0,0,0,214,1,
0,0,48,0,0,0,
4,0,0,0,0,0,
0,0,240,1,0,0,
0,0,0,0,255,255,
255,255,0,0,0,0,
255,255,255,255,0,0,
0,0,112,97,114,97,
109,115,95,83,111,117,
114,99,101,83,105,122,
101,0,102,108,111,97,
116,52,0,171,171,171,
1,0,3,0,1,0,
4,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,130,1,0,0,
112,97,114,97,109,115,
95,79,114,105,103,105,
110,97,108,83,105,122,
101,0,112,97,114,97,
109,115,95,79,117,116,
112,117,116,83,105,122,
101,0,112,97,114,97,
109,115,95,70,114,97,
109,101,67,111,117,110,
116,0,100,119,111,114,
100,0,171,171,0,0,
19,0,1,0,1,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
232,1,0,0,77,105,
99,114,111,115,111,102,
116,32,40,82,41,32,
72,76,83,76,32,83,
104,97,100,101,114,32,
67,111,109,112,105,108,
101,114,32,49,48,46,
49,0,73,83,71,78,
44,0,0,0,1,0,
0,0,8,0,0,0,
32,0,0,0,0,0,
0,0,0,0,0,0,
3,0,0,0,0,0,
0,0,3,3,0,0,
84,69,88,67,79,79,
82,68,0,171,171,171,
79,83,71,78,44,0,
0,0,1,0,0,0,
8,0,0,0,32,0,
0,0,0,0,0,0,
0,0,0,0,3,0,
0,0,0,0,0,0,
15,0,0,0,83,86,
95,84,97,114,103,101,
116,0,171,171,83,72,
69,88,8,4,0,0,
80,0,0,0,2,1,
0,0,106,8,0,1,
89,0,0,4,70,142,
32,0,1,0,0,0,
3,0,0,0,90,0,
0,3,0,96,16,0,
2,0,0,0,88,24,
0,4,0,112,16,0,
2,0,0,0,85,85,
0,0,98,16,0,3,
50,16,16,0,0,0,
0,0,101,0,0,3,
242,32,16,0,0,0,
0,0,104,0,0,2,
4,0,0,0,72,0,
0,141,194,0,0,128,
67,85,21,0,114,0,
16,0,0,0,0,0,
70,16,16,0,0,0,
0,0,70,126,16,0,
2,0,0,0,0,96,
16,0,2,0,0,0,
1,64,0,0,0,0,
0,0,54,32,0,5,
114,0,16,0,0,0,
0,0,70,2,16,0,
0,0,0,0,47,0,
0,5,114,0,16,0,
1,0,0,0,70,2,
16,0,0,0,0,0,
56,0,0,10,114,0,
16,0,1,0,0,0,
70,2,16,0,1,0,
0,0,2,64,0,0,
47,186,232,62,47,186,
232,62,47,186,232,62,
0,0,0,0,25,0,
0,5,114,0,16,0,
1,0,0,0,70,2,
16,0,1,0,0,0,
56,0,0,10,114,0,
16,0,1,0,0,0,
70,2,16,0,1,0,
0,0,2,64,0,0,
0,0,127,67,0,0,
127,67,0,0,127,67,
0,0,0,0,65,0,
0,5,114,0,16,0,
1,0,0,0,70,2,
16,0,1,0,0,0,
51,0,0,10,114,0,
16,0,1,0,0,0,
70,2,16,0,1,0,
0,0,2,64,0,0,
0,0,126,67,0,0,
126,67,0,0,126,67,
0,0,0,0,0,0,
0,10,114,0,16,0,
2,0,0,0,70,2,
16,0,1,0,0,0,
2,64,0,0,0,0,
128,63,0,0,128,63,
0,0,128,63,0,0,
0,0,56,0,0,10,
114,0,16,0,2,0,
0,0,70,2,16,0,
2,0,0,0,2,64,
0,0,129,128,128,59,
129,128,128,59,129,128,
128,59,0,0,0,0,
47,0,0,5,114,0,
16,0,2,0,0,0,
70,2,16,0,2,0,
0,0,56,0,0,10,
114,0,16,0,2,0,
0,0,70,2,16,0,
2,0,0,0,2,64,
0,0,205,204,12,64,
205,204,12,64,205,204,
12,64,0,0,0,0,
25,0,0,5,114,0,
16,0,2,0,0,0,
70,2,16,0,2,0,
0,0,56,0,0,10,
114,0,16,0,3,0,
0,0,70,2,16,0,
1,0,0,0,2,64,
0,0,129,128,128,59,
129,128,128,59,129,128,
128,59,0,0,0,0,
47,0,0,5,114,0,
16,0,3,0,0,0,
70,2,16,0,3,0,
0,0,56,0,0,10,
114,0,16,0,3,0,
0,0,70,2,16,0,
3,0,0,0,2,64,
0,0,205,204,12,64,
205,204,12,64,205,204,
12,64,0,0,0,0,
25,0,0,5,114,0,
16,0,3,0,0,0,
70,2,16,0,3,0,
0,0,0,0,0,8,
114,0,16,0,2,0,
0,0,70,2,16,0,
2,0,0,0,70,2,
16,128,65,0,0,0,
3,0,0,0,0,0,
0,8,114,0,16,0,
0,0,0,0,70,2,
16,0,0,0,0,0,
70,2,16,128,65,0,
0,0,3,0,0,0,
14,32,0,7,114,0,
16,0,0,0,0,0,
70,2,16,0,0,0,
0,0,70,2,16,0,
2,0,0,0,56,0,
0,8,50,0,16,0,
2,0,0,0,70,16,
16,0,0,0,0,0,
70,128,32,0,1,0,
0,0,2,0,0,0,
65,0,0,5,50,0,
16,0,2,0,0,0,
70,0,16,0,2,0,
0,0,15,0,0,10,
130,0,16,0,0,0,
0,0,70,0,16,0,
2,0,0,0,2,64,
0,0,67,113,137,61,
144,69,191,59,0,0,
0,0,0,0,0,0,
26,0,0,5,130,0,
16,0,0,0,0,0,
58,0,16,0,0,0,
0,0,56,0,0,7,
130,0,16,0,0,0,
0,0,58,0,16,0,
0,0,0,0,1,64,
0,0,130,238,83,66,
26,0,0,5,130,0,
16,0,0,0,0,0,
58,0,16,0,0,0,
0,0,49,0,0,7,
114,0,16,0,0,0,
0,0,246,15,16,0,
0,0,0,0,70,2,
16,0,0,0,0,0,
1,0,0,10,114,0,
16,0,0,0,0,0,
70,2,16,0,0,0,
0,0,2,64,0,0,
0,0,128,63,0,0,
128,63,0,0,128,63,
0,0,0,0,0,0,
0,7,114,0,16,0,
0,0,0,0,70,2,
16,0,0,0,0,0,
70,2,16,0,1,0,
0,0,56,0,0,10,
114,32,16,0,0,0,
0,0,70,2,16,0,
0,0,0,0,2,64,
0,0,129,128,128,59,
129,128,128,59,129,128,
128,59,0,0,0,0,
54,0,0,5,130,32,
16,0,0,0,0,0,
1,64,0,0,0,0,
128,63,62,0,0,1,
83,84,65,84,148,0,
0,0,32,0,0,0,
4,0,0,0,0,0,
0,0,2,0,0,0,
27,0,0,0,0,0,
0,0,1,0,0,0,
1,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,1,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
2,0,0,0,0,0,
0,0,4,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0,
0,0,0,0,0,0
};


static const uint32_t sVertexHash[] = 
{
0xf3d845bd,0x81fa4e33,0x4e0ed0c1,0xb0bde9c5,0x58a283c6,0xe53f6b8e,
0x9d1cef10,0x418f8662
};


static const uint32_t sFragmentHash[] =
{
0x5a556ebc,0x8b6c58ae,0x7ecce34d,0xc2cef730,0x9977b1c0,0xcfd43c4c,
0xc0102b32,0x83b86362
};

}

namespace RetroArch
{
class LolaRetroShadersPresentShaderDef : public ShaderDef
{
public:
	LolaRetroShadersPresentShaderDef() : ShaderDef{}
	{
		Name = "present";
		VertexByteCode = RetroArchLolaRetroShadersPresentShaderDefs::sVertexByteCode;
		VertexLength = sizeof(RetroArchLolaRetroShadersPresentShaderDefs::sVertexByteCode);
		VertexHash = RetroArchLolaRetroShadersPresentShaderDefs::sVertexHash;
		FragmentByteCode = RetroArchLolaRetroShadersPresentShaderDefs::sFragmentByteCode;
		FragmentLength = sizeof(RetroArchLolaRetroShadersPresentShaderDefs::sFragmentByteCode);
		FragmentHash = RetroArchLolaRetroShadersPresentShaderDefs::sFragmentHash;
		Format = "";
		AddParam("LR_HDR_SRC", 0, 64, 4, 0.000000f, 0.000000f, 0.000000f, 1.000000f, "--- Source ---");
		AddParam("LR_CONSOLE", 0, 68, 4, 0.000000f, 12.000000f, 0.000000f, 1.000000f, "Console timing (0 auto, see README)");
		AddParam("LR_NORM", 0, 72, 4, 0.000000f, 2.000000f, 0.000000f, 1.000000f, "TV standard (0 auto, 1 NTSC, 2 PAL)");
		AddParam("LR_HIRES", 0, 76, 4, 0.000000f, 2.000000f, 0.000000f, 1.000000f, "Frames over 300 lines (0 auto, 1 interlaced, 2 PC monitor)");
		AddParam("LR_HDR_SIG", 0, 80, 4, 0.000000f, 0.000000f, 0.000000f, 1.000000f, "--- Signal ---");
		AddParam("LR_CABLE", 0, 84, 4, 0.000000f, 4.000000f, 1.000000f, 1.000000f, "Cable (0 RF, 1 Composite, 2 S-Video, 3 RGB, 4 TV show)");
		AddParam("LR_COMB", 0, 88, 4, 0.000000f, 1.000000f, 0.000000f, 1.000000f, "Comb filter (NTSC composite only)");
		AddParam("LR_YTRAP", 0, 92, 4, 0.000000f, 1.000000f, 0.000000f, 0.050000f, "Luma trap in the console (less rainbow)");
		AddParam("LR_DBLEND", 0, 96, 4, 0.000000f, 1.000000f, 0.000000f, 0.050000f, "Dither blend on RGB and S-Video (modern, off on real TVs)");
		AddParam("LR_DBLEND_AUTO", 0, 100, 4, 0.000000f, 1.000000f, 0.000000f, 1.000000f, "Dither blend auto: as composite would (0 off, 1 on)");
		AddParam("LR_SHARP", 0, 104, 4, 0.000000f, 1.000000f, 0.350000f, 0.010000f, "Sharpness");
		AddParam("LR_SAT", 0, 108, 4, 0.000000f, 2.000000f, 1.250000f, 0.010000f, "Colour");
		AddParam("LR_TINT", 0, 112, 4, -30.000000f, 30.000000f, 0.000000f, 1.000000f, "Tint (NTSC, degrees)");
		AddParam("LR_DEMOD", 0, 116, 4, 0.000000f, 3.000000f, 0.000000f, 1.000000f, "Colour decoder (0 auto, 1 standard, 2 US TV, 3 Japanese TV)");
		AddParam("LR_BRIGHT", 0, 120, 4, -0.120000f, 0.120000f, 0.000000f, 0.005000f, "Brightness");
		AddParam("LR_CONTRAST", 0, 124, 4, 0.600000f, 1.400000f, 1.050000f, 0.010000f, "Contrast");
		AddParam("LR_NOISE", 0, 128, 4, 0.000000f, 0.300000f, 0.000000f, 0.005000f, "RF noise");
		AddParam("LR_STEADY", 0, 132, 4, 0.000000f, 1.000000f, 1.000000f, 1.000000f, "No flicker (dot crawl and fields blended as the eye saw them)");
		AddParam("LR_HDR_SHOW", 0, 136, 4, 0.000000f, 0.000000f, 0.000000f, 1.000000f, "--- TV show (cable 4) ---");
		AddParam("LR_TAPE", 0, 140, 4, 0.000000f, 4.000000f, 2.000000f, 1.000000f, "TV show: tape copies (Betacam SP)");
		AddParam("LR_GHOST", 0, 144, 4, 0.000000f, 0.200000f, 0.030000f, 0.005000f, "TV show: antenna ghost");
		AddParam("LR_HDR_BEAM", 0, 148, 4, 0.000000f, 0.000000f, 0.000000f, 1.000000f, "--- Beam ---");
		AddParam("LR_SIG_LO", 0, 152, 4, 0.080000f, 0.400000f, 0.200000f, 0.005000f, "Beam width in dark areas");
		AddParam("LR_SIG_HI", 0, 156, 4, 0.200000f, 0.700000f, 0.440000f, 0.005000f, "Beam width on white");
		AddParam("LR_HFOCUS", 0, 160, 4, 0.000000f, 1.500000f, 0.500000f, 0.010000f, "Horizontal focus");
		AddParam("LR_GAMMA", 0, 164, 4, 2.000000f, 2.800000f, 2.400000f, 0.010000f, "Tube gamma");
		AddParam("LR_PERSIST", 0, 168, 4, 0.000000f, 0.800000f, 0.080000f, 0.010000f, "Phosphor afterglow");
		AddParam("LR_CONV", 0, 172, 4, 0.000000f, 1.500000f, 0.400000f, 0.010000f, "Misconvergence (px)");
		AddParam("LR_SMOOTH", 0, 176, 4, 0.000000f, 2.000000f, 0.000000f, 0.100000f, "Scanline smoothing (screen pixels, less moire)");
		AddParam("LR_HDR_MASK", 0, 180, 4, 0.000000f, 0.000000f, 0.000000f, 1.000000f, "--- Mask ---");
		AddParam("LR_MASK_TYPE", 0, 184, 4, 0.000000f, 4.000000f, 2.000000f, 1.000000f, "Mask (0 none, 1 aperture, 2 slot, 3 shadow, 4 projection)");
		AddParam("LR_MASK_STR", 0, 188, 4, 0.000000f, 1.000000f, 0.500000f, 0.010000f, "Mask strength");
		AddParam("LR_MASK_TRIADS", 0, 192, 4, 150.000000f, 900.000000f, 360.000000f, 10.000000f, "Mask triads per screen height");
		AddParam("LR_MASK_PX", 0, 196, 4, 0.000000f, 6.000000f, 0.000000f, 1.000000f, "Mask on screen pixels (0 off, 1 auto, 2-6 px per triad)");
		AddParam("LR_DAMPER", 0, 200, 4, 0.000000f, 1.000000f, 1.000000f, 0.100000f, "Damper wires of the aperture grille (0 off, 1 as on the tube)");
		AddParam("LR_WHITE", 0, 204, 4, 6500.000000f, 9700.000000f, 8500.000000f, 100.000000f, "White point (K)");
		AddParam("LR_PHOS", 0, 208, 4, 0.000000f, 4.000000f, 0.000000f, 1.000000f, "Phosphors (0 auto, 1 sRGB, 2 SMPTE-C, 3 EBU, 4 Japanese P22)");
		AddParam("LR_HDR_GLASS", 0, 212, 4, 0.000000f, 0.000000f, 0.000000f, 1.000000f, "--- Glass ---");
		AddParam("LR_CURV_X", 0, 216, 4, 0.000000f, 0.150000f, 0.045000f, 0.005000f, "Curvature horizontal");
		AddParam("LR_CURV_Y", 0, 220, 4, 0.000000f, 0.150000f, 0.060000f, 0.005000f, "Curvature vertical");
		AddParam("LR_BEND", 0, 224, 4, 0.000000f, 1.000000f, 0.300000f, 0.050000f, "Raster bend (share of the glass curvature the picture follows)");
		AddParam("LR_CORNER", 0, 228, 4, 0.000000f, 0.100000f, 0.045000f, 0.005000f, "Rounded corners");
		AddParam("LR_GLOW", 0, 232, 4, 0.000000f, 0.400000f, 0.060000f, 0.010000f, "Glass glow");
		AddParam("LR_GLOW_SIZE", 0, 236, 4, 0.200000f, 1.500000f, 0.500000f, 0.050000f, "Glass glow size");
		AddParam("LR_VIGNETTE", 0, 240, 4, 0.000000f, 0.700000f, 0.300000f, 0.010000f, "Darker edges");
		AddParam("LR_OVERSCAN", 0, 244, 4, -0.080000f, 0.120000f, 0.050000f, 0.005000f, "Overscan (negative adds a black border)");
		AddParam("LR_OVERSCAN_V", 0, 248, 4, -0.100000f, 0.120000f, 0.000000f, 0.005000f, "Overscan height (added to Overscan, height only)");
		AddParam("LR_FILL", 0, 252, 4, 0.000000f, 1.000000f, 0.000000f, 1.000000f, "Picture height (0 TV field, 1 the core's lines fill it)");
		AddParam("LR_LIN_X", 0, 256, 4, -0.150000f, 0.150000f, 0.000000f, 0.010000f, "Linearity error horizontal (+ left squeezed)");
		AddParam("LR_LIN_Y", 0, 260, 4, -0.150000f, 0.150000f, 0.000000f, 0.010000f, "Linearity error vertical (+ top squeezed)");
		AddParam("LR_REFLECT", 0, 264, 4, 0.000000f, 3.000000f, 0.200000f, 0.100000f, "Room reflection on the glass (% of white)");
		AddParam("LR_HDR_MON", 0, 268, 4, 0.000000f, 0.000000f, 0.000000f, 1.000000f, "--- Monitor in millimetres (PC monitors, Amiga 1084S) ---");
		AddParam("LR_MON_MM", 0, 272, 4, 0.000000f, 1.000000f, 0.000000f, 1.000000f, "15 kHz monitor in mm (PC monitors always)");
		AddParam("LR_MON_SIZE", 0, 276, 4, 10.000000f, 29.000000f, 15.000000f, 1.000000f, "Monitor size (inches)");
		AddParam("LR_MON_PITCH", 0, 280, 4, 0.200000f, 1.000000f, 0.280000f, 0.010000f, "Dot pitch (mm)");
		AddParam("LR_MON_PITCH_V", 0, 284, 4, 0.000000f, 2.000000f, 0.000000f, 0.010000f, "Slot mask: vertical pitch (mm, 0 = twice the dot pitch)");
		AddParam("LR_MON_SPOT_LO", 0, 288, 4, 0.100000f, 1.000000f, 0.300000f, 0.010000f, "Spot size in dark areas (mm)");
		AddParam("LR_MON_SPOT_HI", 0, 292, 4, 0.150000f, 1.500000f, 0.450000f, 0.010000f, "Spot size on white (mm)");
		AddParam("LR_MON_CORNER", 0, 296, 4, 1.000000f, 2.500000f, 1.400000f, 0.050000f, "Spot size in the corners (x centre)");
		AddParam("LR_SCREEN_H", 0, 300, 4, 0.000000f, 100.000000f, 0.000000f, 0.500000f, "Real size: your screen's height (0 = fill the screen)");
		AddParam("LR_SCREEN_UNIT", 0, 304, 4, 0.000000f, 1.000000f, 0.000000f, 1.000000f, "Real size: unit of that height (0 cm, 1 inch)");
		AddParam("LR_BACKDROP", 0, 308, 4, 0.000000f, 11.000000f, 0.000000f, 1.000000f, "Around the tube (0 black, 1 room, 2-11 scenes, see README)");
		AddParam("LR_ROOM", 0, 312, 4, 0.000000f, 30.000000f, 1.000000f, 0.500000f, "Room light (1 dim room, 3 lit room, 20 daylight)");
		AddParam("LR_SPILL", 0, 316, 4, 0.000000f, 3.000000f, 1.000000f, 0.100000f, "Screen light on the casing (0 off, 1 as on the real one)");
		AddParam("LR_SCENE_SPEED", 0, 320, 4, 0.000000f, 3.000000f, 1.000000f, 0.100000f, "Scene speed (0 still, 1 normal)");
		AddParam("MVP", 0, 0, 64, 0.000000f, 0.000000f, 0.000000f, 0.000000f, "");
		AddParam("SourceSize", -1, 0, 16, 0.000000f, 0.000000f, 0.000000f, 0.000000f, "");
		AddParam("OriginalSize", -1, 16, 16, 0.000000f, 0.000000f, 0.000000f, 0.000000f, "");
		AddParam("OutputSize", -1, 32, 16, 0.000000f, 0.000000f, 0.000000f, 0.000000f, "");
		AddParam("FrameCount", -1, 48, 4, 0.000000f, 0.000000f, 0.000000f, 0.000000f, "");
		AddSampler("Source", 2);
/*
VertexSource = %*VERTEX_SOURCE*%;
*/
/*
FragmentSource = %*FRAGMENT_SOURCE*%;
*/
	}
};
}
