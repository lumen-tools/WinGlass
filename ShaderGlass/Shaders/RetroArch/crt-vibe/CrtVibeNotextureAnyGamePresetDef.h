/*
WinGlass preset crt-vibe / notexture-any-game from CRT Vibe, a slang port of the ReShade presets by Vilithos (crt-vibe/notexture-any-game.slangp):
https://github.com/lumen-tools/WinGlass/tree/main/crt-vibe
See original file for credits and usage license. 
This file is auto-generated, do not modify directly.
*/

#pragma once

namespace RetroArch
{
class CrtVibeNotextureAnyGamePresetDef : public PresetDef
{
public:
	CrtVibeNotextureAnyGamePresetDef() : PresetDef{}
	{
		Name = "notexture-any-game";
		Category = "crt-vibe";
	}

	void Build() {
         	ShaderDefs.push_back(CrtVibeShadersCvLumasharpenShaderDef()
.Param("filter_linear", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvDitherShaderDef()
.Param("alias", "NB_IN")
.Param("filter_linear", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvNeobloomDownShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "1024")
.Param("scale_y", "1024"));
         	ShaderDefs.push_back(CrtVibeShadersCvMipShaderDef()
.Param("alias", "NB_MIP1")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "512")
.Param("scale_y", "512"));
         	ShaderDefs.push_back(CrtVibeShadersCvMipShaderDef()
.Param("alias", "NB_MIP2")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "256")
.Param("scale_y", "256"));
         	ShaderDefs.push_back(CrtVibeShadersCvMipShaderDef()
.Param("alias", "NB_MIP3")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "128")
.Param("scale_y", "128"));
         	ShaderDefs.push_back(CrtVibeShadersCvMipShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "64")
.Param("scale_y", "64"));
         	ShaderDefs.push_back(CrtVibeShadersCvMipShaderDef()
.Param("alias", "NB_MIP5")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "32")
.Param("scale_y", "32"));
         	ShaderDefs.push_back(CrtVibeShadersCvMipShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "16")
.Param("scale_y", "16"));
         	ShaderDefs.push_back(CrtVibeShadersCvMipShaderDef()
.Param("alias", "NB_MIP7")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "8")
.Param("scale_y", "8"));
         	ShaderDefs.push_back(CrtVibeShadersCvNeobloomSplitShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.5")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvNeobloomBlurxShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source"));
         	ShaderDefs.push_back(CrtVibeShadersCvNeobloomBluryShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source"));
         	ShaderDefs.push_back(CrtVibeShadersCvNeobloomBlendShaderDef()
.Param("alias", "AG_IN")
.Param("filter_linear", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvAmbientSceneShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "32")
.Param("scale_y", "32"));
         	ShaderDefs.push_back(CrtVibeShadersCvAmbientAverageShaderDef()
.Param("alias", "AG_SCENE")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "2")
.Param("scale_y", "2"));
         	ShaderDefs.push_back(CrtVibeShadersCvAmbientBrightShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.0625")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvAmbientBlurHShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source"));
         	ShaderDefs.push_back(CrtVibeShadersCvAmbientBlurVShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source"));
         	ShaderDefs.push_back(CrtVibeShadersCvAmbientBlendShaderDef()
.Param("alias", "CV_ROYALE_IN")
.Param("filter_linear", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvRoyaleApproxVShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale_type_x", "viewport")
.Param("scale_type_y", "viewport")
.Param("scale_x", "1.0")
.Param("scale_y", "0.25"));
         	ShaderDefs.push_back(CrtVibeShadersCvRoyaleApproxHShaderDef()
.Param("alias", "CV_APPROX")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.25")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvRoyaleBlurVShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source"));
         	ShaderDefs.push_back(CrtVibeShadersCvRoyaleBlurHShaderDef()
.Param("alias", "CV_HALATION")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source"));
         	ShaderDefs.push_back(CrtVibeShadersCvRoyaleMaskShaderDef()
.Param("alias", "CV_MASKED")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvRoyaleBrightpassShaderDef()
.Param("alias", "CV_BRIGHT")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvRoyaleBloomVShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvRoyaleBloomHShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvRoyaleGeometryShaderDef()
.Param("alias", "BB_IN")
.Param("filter_linear", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvBesselPrefilterShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.25")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvBesselHShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source"));
         	ShaderDefs.push_back(CrtVibeShadersCvBesselVShaderDef()
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source"));
         	ShaderDefs.push_back(CrtVibeShadersCvBesselBlendShaderDef()
.Param("filter_linear", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
         	ShaderDefs.push_back(CrtVibeShadersCvDebandShaderDef()
.Param("filter_linear", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport"));
            OverrideParam("CV_AG_ADAPT", (float)0.700000);
            OverrideParam("CV_AG_BLACK_LEVEL", (float)4.000000);
            OverrideParam("CV_AG_DIRT", (float)1.000000);
            OverrideParam("CV_AG_INTENSITY", (float)1.000000);
            OverrideParam("CV_AG_TINT", (float)1.000000);
            OverrideParam("CV_BB_GAMMA", (float)2.200000);
            OverrideParam("CV_BB_INTENSITY", (float)1.000000);
            OverrideParam("CV_BB_KNEE", (float)0.500000);
            OverrideParam("CV_BB_SATURATION", (float)1.000000);
            OverrideParam("CV_BB_THRESHOLD", (float)0.700000);
            OverrideParam("CV_BLOOM_EXCESS", (float)0.100000);
            OverrideParam("CV_BLOOM_UNDER", (float)0.300000);
            OverrideParam("CV_BORDER_COMPRESS", (float)4.500000);
            OverrideParam("CV_BORDER_DARK", (float)2.000000);
            OverrideParam("CV_BORDER_SIZE", (float)0.030000);
            OverrideParam("CV_CONTRAST", (float)1.000000);
            OverrideParam("CV_DEBAND_RANGE", (float)24.000000);
            OverrideParam("CV_DEBAND_T1", (float)0.007000);
            OverrideParam("CV_DEBAND_T2", (float)0.040000);
            OverrideParam("CV_DIFFUSION", (float)0.030000);
            OverrideParam("CV_DITHER", (float)0.200000);
            OverrideParam("CV_DITHER_MODE", (float)0.000000);
            OverrideParam("CV_DITHER_QUANT", (float)0.000000);
            OverrideParam("CV_GEOM_MODE", (float)1.000000);
            OverrideParam("CV_GEOM_RADIUS", (float)2.500000);
            OverrideParam("CV_GEOM_VIEW_DIST", (float)2.000000);
            OverrideParam("CV_HALATION", (float)0.010000);
            OverrideParam("CV_MASK_TYPE", (float)2.000000);
            OverrideParam("CV_NB_INTENSITY", (float)0.001000);
            OverrideParam("CV_NB_MAX_BRIGHTNESS", (float)75.000000);
            OverrideParam("CV_NB_MEAN", (float)0.326000);
            OverrideParam("CV_NB_MODE", (float)1.000000);
            OverrideParam("CV_NB_PADDING", (float)0.029000);
            OverrideParam("CV_NB_SATURATION", (float)2.500000);
            OverrideParam("CV_NB_SIGMA", (float)4.000000);
            OverrideParam("CV_NB_VARIANCE", (float)1.079000);
            OverrideParam("CV_OVERSCAN_X", (float)1.000000);
            OverrideParam("CV_OVERSCAN_Y", (float)1.000000);
            OverrideParam("CV_PHOS_OFFSET_B", (float)0.000000);
            OverrideParam("CV_PHOS_OFFSET_G", (float)0.000000);
            OverrideParam("CV_PHOS_OFFSET_R", (float)0.000000);
            OverrideParam("CV_PHOS_SHARP_X", (float)0.000000);
            OverrideParam("CV_PHOS_SHARP_Y", (float)0.000000);
            OverrideParam("CV_PHOS_THICK_X", (float)0.330000);
            OverrideParam("CV_PHOS_THICK_Y", (float)0.330000);
            OverrideParam("CV_SHARP_BIAS", (float)1.000000);
            OverrideParam("CV_SHARP_CLAMP", (float)0.035000);
            OverrideParam("CV_SHARP_PATTERN", (float)0.000000);
            OverrideParam("CV_SHARP_STRENGTH", (float)0.403000);
            OverrideParam("CV_TRIAD_HEIGHT", (float)0.900000);
            OverrideParam("CV_TRIAD_WIDTH", (float)3.000000);
	}
};
}
