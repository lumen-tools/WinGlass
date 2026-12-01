/*
WinGlass Extras preset extras / MotionBlur from WinGlass Extras (extras/MotionBlur.slangp):
https://github.com/lumen-tools/WinGlass/tree/main/Extras
See original file for credits and usage license. 
This file is auto-generated, do not modify directly.
*/

#pragma once

namespace RetroArch
{
class ExtrasMotionBlurPresetDef : public PresetDef
{
public:
	ExtrasMotionBlurPresetDef() : PresetDef{}
	{
		Name = "MotionBlur";
		Category = "extras";
	}

	void Build() {
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbPyramidShaderDef()
.Param("alias", "MBPyr1")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.5")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbDownsampleShaderDef()
.Param("alias", "MBPyr2")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.5")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbDownsampleShaderDef()
.Param("alias", "MBPyr3")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.5")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbDownsampleShaderDef()
.Param("alias", "MBPyr4")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.5")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbDownsampleShaderDef()
.Param("alias", "MBPyr5")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.5")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbLk4ShaderDef()
.Param("alias", "MBLK4")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "1.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbLk3ShaderDef()
.Param("alias", "MBLK3")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "2.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbLk2ShaderDef()
.Param("alias", "MBLK2")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "2.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbLk1ShaderDef()
.Param("alias", "MBLK1")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "2.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbDownsampleShaderDef()
.Param("alias", "MBDS1")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.5")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbDownsampleShaderDef()
.Param("alias", "MBDS2")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.5")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbDownsampleShaderDef()
.Param("alias", "MBDS3")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "0.5")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbUp3ShaderDef()
.Param("alias", "MBUp3")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "2.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbUp2ShaderDef()
.Param("alias", "MBUp2")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "2.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbUp1ShaderDef()
.Param("alias", "MBUp1")
.Param("filter_linear", "true")
.Param("float_framebuffer", "true")
.Param("scale", "2.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbRepeatShaderDef()
.Param("alias", "MBRepeat")
.Param("filter_linear", "false")
.Param("float_framebuffer", "true")
.Param("scale_type", "absolute")
.Param("scale_x", "1")
.Param("scale_y", "1")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbPreviousShaderDef()
.Param("alias", "MBPrev")
.Param("filter_linear", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport")
.Param("wrap_mode", "clamp_to_edge"));
         	ShaderDefs.push_back(ExtrasShadersMotionblurMbFinalShaderDef()
.Param("filter_linear", "true")
.Param("scale", "1.0")
.Param("scale_type", "viewport")
.Param("wrap_mode", "clamp_to_edge"));
	}
};
}
