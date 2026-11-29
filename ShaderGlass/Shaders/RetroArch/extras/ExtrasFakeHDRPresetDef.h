/*
WinGlass Extras preset extras / FakeHDR from WinGlass Extras (extras/FakeHDR.slangp):
https://github.com/lumen-tools/WinGlass/tree/main/Extras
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
