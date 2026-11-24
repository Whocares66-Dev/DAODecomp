#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"

namespace Graphics {
class MaterialArtParameter;
class MaterialParam;
class MaterialPass;

// The material builder's <Pass> (kind 0x10). vftable 0x00AF4DE4: Build 0x0050B2C0, ReadAttributes 0x00509090, GetKind,
// five folded getters (name +8, 0x00A11390, pixel shader +0x40, state +0x5C, the built pass +0xE8), SetName (folded
// 0x0050C500), SetVertexShader 0x00509610, SetPixelShader 0x005093A0, SetState (folded with
// MaterialEffectParamTemp::SetEffectID 0x00509F60), AddParam 0x0050BD20, AddInternalParam 0x0050BE00,
// AddRequiredStream 0x0050BD10. 0xEC bytes: constructor 0x0050C3F0, destructor 0x0050C510. A pass with an effect
// (+0x78 not empty) builds a MaterialEffectPass, otherwise a MaterialPass.
class MaterialPassTemp : public MaterialBuilderTemp {
public:
    MaterialPassTemp();
    virtual ~MaterialPassTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual const ECBase::ECString* GetName();              // slot 4 (folded 0x004F9390)
    virtual void vf14();                                    // slot 5 (folded 0x00A11390)
    virtual const ECBase::ECString* GetPixelShader();       // slot 6 (folded 0x00571500)
    virtual const ECBase::ECString* GetState();             // slot 7 (folded 0x0054F890)
    virtual MaterialPass* GetPass();                        // slot 8 (folded 0x0069A0D0)
    virtual void SetName(const ECBase::ECString& name);
    virtual void SetVertexShader(const ECBase::ECString& value);
    virtual void SetPixelShader(const ECBase::ECString& value);
    virtual void SetState(const ECBase::ECString& value);
    virtual void AddParam(MaterialArtParameter* parameter, bool fromSet);
    virtual void AddInternalParam(MaterialParam* parameter, bool fromSet);
    virtual void AddRequiredStream(const ECBase::ECString& name);
    void BuildPass();                                       // 0x0050AF10
    void BuildEffectPass();                                 // 0x0050B0C0
    void AddEffectStage(const ECBase::ECString& stage);     // 0x0050BEE0

    ECBase::ECString name;                                  // +0x08
    ECBase::ECString vertexShader;                          // +0x24
    ECBase::ECString pixelShader;                           // +0x40
    ECBase::ECString state;                                 // +0x5C
    ECBase::ECString effect;                                // +0x78
    ECBase::ECDynArray<MaterialArtParameter*> params;       // +0x94
    ECBase::ECDynArray<MaterialParam*> internalParams;      // +0xA4
    ECBase::ECDynArray<ECBase::ECString> requiredStreams;   // +0xB4
    ECBase::ECDynArray<ECBase::ECString> effectStages;      // +0xC4
    Map<unsigned int, void*> paramsById;                    // +0xD4, art and internal parameters by name id
    MaterialPass* pass;                                     // +0xE8
};
}
