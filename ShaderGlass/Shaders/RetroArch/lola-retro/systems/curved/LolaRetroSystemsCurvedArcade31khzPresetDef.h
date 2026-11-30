/*
WinGlass preset lola-retro/systems/curved / arcade-31khz imported from Lola Retro (lola-retro/systems/curved/arcade-31khz.slangp):
https://github.com/zoran123456/lola-retro
See original file for credits and usage license. 
This file is auto-generated, do not modify directly.
*/

#pragma once

namespace RetroArch
{
class LolaRetroSystemsCurvedArcade31khzPresetDef : public PresetDef
{
public:
	LolaRetroSystemsCurvedArcade31khzPresetDef() : PresetDef{}
	{
		Name = "arcade-31khz";
		Category = "lola-retro/systems/curved";
	}

	void Build() {
         	ShaderDefs.push_back(LolaRetroShadersNativeShaderDef()
.Param("filter_linear", "false")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(LolaRetroShadersEncodeShaderDef()
.Param("alias", "LR_Signal")
.Param("filter_linear", "false")
.Param("float_framebuffer", "true")
.Param("scale_type_x", "absolute")
.Param("scale_type_y", "source")
.Param("scale_x", "2560")
.Param("scale_y", "1.0")
.Param("wrap_mode", "clamp_to_border"));
         	ShaderDefs.push_back(LolaRetroShadersDecodeShaderDef()
.Param("alias", "LR_Decoded")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_border"));
         	ShaderDefs.push_back(LolaRetroShadersGlowHShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type_x", "source")
.Param("scale_type_y", "source")
.Param("scale_x", "0.125")
.Param("scale_y", "0.5")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(LolaRetroShadersGlowVShaderDef()
.Param("alias", "LR_Glow")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(LolaRetroShadersBeamShaderDef()
.Param("alias", "LR_Beam")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type_x", "absolute")
.Param("scale_type_y", "source")
.Param("scale_x", "8192")
.Param("scale_y", "2.05")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(LolaRetroShadersCrtShaderDef()
.Param("alias", "LR_CRT")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(LolaRetroShadersPresentShaderDef()
.Param("filter_linear", "false")
.Param("scale", "1.0")
.Param("scale_type", "viewport")
.Param("wrap_mode", "clamp_to_edge"));
            OverrideParam("LR_BEND", (float)0.300000);
            OverrideParam("LR_BRIGHT", (float)0.000000);
            OverrideParam("LR_CABLE", (float)3.000000);
            OverrideParam("LR_COMB", (float)0.000000);
            OverrideParam("LR_CONSOLE", (float)12.000000);
            OverrideParam("LR_CONTRAST", (float)1.050000);
            OverrideParam("LR_CONV", (float)0.300000);
            OverrideParam("LR_CORNER", (float)0.045000);
            OverrideParam("LR_CURV_X", (float)0.010000);
            OverrideParam("LR_CURV_Y", (float)0.020000);
            OverrideParam("LR_DEMOD", (float)0.000000);
            OverrideParam("LR_GAMMA", (float)2.400000);
            OverrideParam("LR_GLOW", (float)0.060000);
            OverrideParam("LR_GLOW_SIZE", (float)0.500000);
            OverrideParam("LR_HFOCUS", (float)0.300000);
            OverrideParam("LR_MASK_STR", (float)0.500000);
            OverrideParam("LR_MASK_TRIADS", (float)600.000000);
            OverrideParam("LR_MASK_TYPE", (float)2.000000);
            OverrideParam("LR_MON_CORNER", (float)1.500000);
            OverrideParam("LR_MON_MM", (float)0.000000);
            OverrideParam("LR_MON_PITCH", (float)0.810000);
            OverrideParam("LR_MON_PITCH_V", (float)0.610000);
            OverrideParam("LR_MON_SIZE", (float)28.000000);
            OverrideParam("LR_MON_SPOT_HI", (float)1.330000);
            OverrideParam("LR_MON_SPOT_LO", (float)0.570000);
            OverrideParam("LR_NOISE", (float)0.000000);
            OverrideParam("LR_NORM", (float)0.000000);
            OverrideParam("LR_OVERSCAN", (float)-0.020000);
            OverrideParam("LR_OVERSCAN_V", (float)-0.005000);
            OverrideParam("LR_PERSIST", (float)0.050000);
            OverrideParam("LR_PHOS", (float)0.000000);
            OverrideParam("LR_REFLECT", (float)0.200000);
            OverrideParam("LR_SAT", (float)1.080000);
            OverrideParam("LR_SHARP", (float)0.000000);
            OverrideParam("LR_SIG_HI", (float)0.500000);
            OverrideParam("LR_SIG_LO", (float)0.300000);
            OverrideParam("LR_STEADY", (float)1.000000);
            OverrideParam("LR_TINT", (float)0.000000);
            OverrideParam("LR_VIGNETTE", (float)0.250000);
            OverrideParam("LR_WHITE", (float)9700.000000);
            OverrideParam("LR_YTRAP", (float)0.750000);
	}
};
}
