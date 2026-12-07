#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"
namespace Graphics { class MaterialArtParameter; }

namespace Graphics
{

class MaterialParam;

// The material builder's <EffectParam>: a parameter fed by a frame-buffer
// effect's resource. vftable: Build 0x00509FB0, ReadAttributes 0x0050A8C0, slot
// 4 0x0096CDA0. 0xC0 bytes; the constructor 0x00509DD0 (kind 0x800) presets
// stage 0xFFFF, param 0, paramKind 0x13, art 0. Its name (+0x24) and effect
// name (+0x40) setters are folded with MaterialPassTemp's SetVertexShader
// 0x00509610 and SetPixelShader 0x005093A0.
class MaterialEffectParamTemp : public MaterialBuilderTemp
{
  public:
    MaterialEffectParamTemp();
    virtual ~MaterialEffectParamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual MaterialParam *GetParam();                  // slot 4, 0x0096CDA0 (mov eax,[ecx+0xB4];
                                                        // ret): the parameter at +0xB4
    void SetParamName(const ECBase::ECString &value);   // +0x24
    void SetEffectName(const ECBase::ECString &value);  // +0x40
    void SetEffectID(const ECBase::ECString &value);    // 0x00509F60
    void SetResourceID(const ECBase::ECString &value);  // 0x00509F70
    void SetStage(const ECBase::ECString &value);       // 0x00509F80
    void SetSamplerName(const ECBase::ECString &value); // 0x00509FA0

    ECBase::ECString type;       // +0x08
    ECBase::ECString name;       // +0x24
    ECBase::ECString effectName; // +0x40
    ECBase::ECString effectID;   // +0x5C
    ECBase::ECString resourceID; // +0x78
    unsigned short stage;        // +0x94
    unsigned short pad96;
    ECBase::ECString samplerName; // +0x98
    int param;                    // +0xB4, a shader parameter (float or vector resources)
    int paramKind;                // +0xB8, 0x13; stored into the parameter at +0x20
    Graphics::MaterialArtParameter * art;                      // +0xBC, a MaterialArtEffectTexture* (texture resources)
};

} // namespace Graphics
