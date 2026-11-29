/*
ShaderGlass preset extras / FakeHDR imported from RetroArch:
https://github.com/libretro/slang-shaders/blob/a4f3aeec04fcb2624ec6df5dd17e38f9b575eab9/extras/FakeHDR.slangp
See original file for credits and usage license. 
This file is auto-generated, do not modify directly.
*/

#pragma once

namespace RetroArch
{
class ExtrasFakeHDRPresetDef : public PresetDef
{
public:
	ExtrasFakeHDRPresetDef() : PresetDef{}
	{
		Name = "FakeHDR";
		Category = "extras";
	}

	void Build() {
         	ShaderDefs.push_back(ExtrasShadersFakehdrShaderDef()
.Param("filter_linear", "true")
.Param("scale", "1.0")
.Param("scale_type", "source")
.Param("wrap_mode", "clamp_to_edge"));
	}
};
}
