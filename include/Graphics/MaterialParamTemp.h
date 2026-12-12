#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"

namespace Graphics
{
class MaterialArtParameter;

// The material builder's <Param>: an artist parameter read from XML, turned
// into a MaterialArtParameter by Build. vftable: Build 0x00509580,
// ReadAttributes 0x0050A4A0, GetParam 0x0050AC40 (slot 4). 0xD8 bytes; the
// constructor 0x0050AA90 (kind 0x20) presets stage 0xFFFF, size 1, min
// "-10000", max "10000", the default "". The setters are tiny string
// assignments; the linker folded several with MaterialPassTemp's and
// MaterialEffectParamTemp's (+0x24 with SetVertexShader 0x00509610, +0x40 with
// SetPixelShader 0x005093A0).
class MaterialParamTemp : public MaterialBuilderTemp
{
  public:
    MaterialParamTemp();
    virtual ~MaterialParamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual MaterialArtParameter *GetParam();
    void SetType(const ECBase::ECString &value);        // +0x08 (folded 0x0050C500)
    void SetParamName(const ECBase::ECString &value);   // +0x24 (folded with SetVertexShader 0x00509610)
    void SetDefault(const ECBase::ECString &value);     // +0x40 (folded with SetPixelShader 0x005093A0)
    void SetStage(const ECBase::ECString &value);       // 0x00509340
    void SetSize(const ECBase::ECString &value);        // 0x00509360
    void SetSamplerName(const ECBase::ECString &value); // 0x00509380
    void SetUsage(const ECBase::ECString &value);       // 0x00509390
    void SetMin(const ECBase::ECString &value);         // 0x005093B0
    void SetMax(const ECBase::ECString &value);         // 0x005093C0
    MaterialArtParameter *CreateArt();                  // 0x005093D0

    ECBase::ECString type;         // +0x08 (MaterialBuilderTemp::SetName): "Texture",
                                   // "Float", "Vector4f", ...
    ECBase::ECString name;         // +0x24
    ECBase::ECString defaultValue; // +0x40
    int size;                      // +0x5C
    ECBase::ECString min;          // +0x60
    ECBase::ECString max;          // +0x7C
    unsigned short stage;          // +0x98
    ECBase::ECString samplerName;  // +0x9C
    ECBase::ECString usage;        // +0xB8
    MaterialArtParameter *art;     // +0xD4
};

} // namespace Graphics
