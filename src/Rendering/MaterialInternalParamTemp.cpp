void __cdecl operator delete(void*) throw();
#include "../../include/Graphics/MaterialInternalParamTemp.h"

// Bridge the recovered 28-byte string storage to the executable's VC8 string signature.
template<class T> __forceinline const ECBase::ECString& MaterialBuilderName(const T& value)
{ return reinterpret_cast<const ECBase::ECString&>(value); }

class String {
public:
    int WideToLongSigned();   // called with the argument in ecx, no stack args
};

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);


namespace Graphics {
class MaterialTextureParam;
}

namespace Graphics {
class MaterialTextureParam : public MaterialParam {
public:
    static MaterialTextureParam* Create(void* name, void* samplerName, unsigned short stage);
};
}

struct TmpStr {
    int x0;
    void* p;
    int x8;
    int xc;
    int x10;
    int x14;
    unsigned cap;
    TmpStr() {}
    ~TmpStr() {
        if (cap >= 16) ::operator delete(p);
    }
};

// From src/Rendering/0x00509770_Graphics_MaterialInternalParamTemp_MaterialInternalParamTemp.cpp
// FUNCTION: 0x00509770
Graphics::MaterialInternalParamTemp::MaterialInternalParamTemp() : MaterialBuilderTemp(0x40)
{
    stage = 0xffff;
    unk60 = 0;
}

// From src/Rendering/0x005097F0_Graphics_MaterialInternalParamTemp_GetParam.cpp
// FUNCTION: 0x005097F0
int Graphics::MaterialInternalParamTemp::GetParam()
{
    return (int)unk60;
}

// From src/Rendering/0x00509800_Graphics_MaterialInternalParamTemp_MaterialInternalParamTemp.cpp
// FUNCTION: 0x00509800
Graphics::MaterialInternalParamTemp::~MaterialInternalParamTemp()
{
}

// From src/Rendering/0x00509870_Graphics_MaterialInternalParamTemp_SetUsage.cpp
// FUNCTION: 0x00509870
void Graphics::MaterialInternalParamTemp::SetUsage(ECBase::ECString& value)
{
    if (value.EqualsNoCase(L"Projection")) { unk64 = 0x21; return; }
    if (value.EqualsNoCase(L"ProjectionTrans")) { unk64 = 0x22; return; }
    if (value.EqualsNoCase(L"View")) { unk64 = 0x23; return; }
    if (value.EqualsNoCase(L"ViewTrans")) { unk64 = 0x24; return; }
    if (value.EqualsNoCase(L"ViewInv")) { unk64 = 0x25; return; }
    if (value.EqualsNoCase(L"ViewInvTrans")) { unk64 = 0x26; return; }
    if (value.EqualsNoCase(L"Object")) { unk64 = 0x1; return; }
    if (value.EqualsNoCase(L"ObjectTrans")) { unk64 = 0x2; return; }
    if (value.EqualsNoCase(L"Part")) { unk64 = 0x3; return; }
    if (value.EqualsNoCase(L"PartTrans")) { unk64 = 0x4; return; }
    if (value.EqualsNoCase(L"PartInv")) { unk64 = 0x5; return; }
    if (value.EqualsNoCase(L"PartInvTrans")) { unk64 = 0x6; return; }
    if (value.EqualsNoCase(L"ModelViewProjection")) { unk64 = 0x7; return; }
    if (value.EqualsNoCase(L"ModelViewProjectionTrans")) { unk64 = 0x8; return; }
    if (value.EqualsNoCase(L"ModelView")) { unk64 = 0x9; return; }
    if (value.EqualsNoCase(L"ModelViewTrans")) { unk64 = 0xa; return; }
    if (value.EqualsNoCase(L"ModelViewInv")) { unk64 = 0xb; return; }
    if (value.EqualsNoCase(L"ModelViewInvTrans")) { unk64 = 0xc; return; }
    if (value.EqualsNoCase(L"ViewProjection")) { unk64 = 0x27; return; }
    if (value.EqualsNoCase(L"Billboard")) { unk64 = 0xd; return; }
    if (value.EqualsNoCase(L"BillboardTrans")) { unk64 = 0xe; return; }
    if (value.EqualsNoCase(L"ApplicationTime")) { unk64 = 0x29; return; }
    if (value.EqualsNoCase(L"BonePalette")) { unk64 = 0x12; return; }
    if (value.EqualsNoCase(L"FocalPlane")) { unk64 = 0x2a; return; }
    if (value.EqualsNoCase(L"FrameTime")) { unk64 = 0x2b; return; }
    if (value.EqualsNoCase(L"ExternalColor")) { unk64 = 0x10; return; }
    if (value.EqualsNoCase(L"FlipbookCoord")) { unk64 = 0xf; return; }
    if (value.EqualsNoCase(L"HeadBonePositionAndIndex")) { unk64 = 0x1e; return; }
    if (value.EqualsNoCase(L"SkyParameters")) { unk64 = 0x2c; return; }
    if (value.EqualsNoCase(L"CloudParameters")) { unk64 = 0x2d; return; }
    if (value.EqualsNoCase(L"FogParameters")) { unk64 = 0x2e; return; }
    if (value.EqualsNoCase(L"WaterFogParameters")) { unk64 = 0x2f; return; }
    if (value.EqualsNoCase(L"LightsArray")) { unk64 = 0x11; return; }
    if (value.EqualsNoCase(L"IrradianceParams")) { unk64 = 0x1b; return; }
    if (value.EqualsNoCase(L"SpeedTreeWindMatrices")) { unk64 = 0x1c; return; }
    if (value.EqualsNoCase(L"SpeedTreeWindLeafAngles")) { unk64 = 0x1d; return; }
    if (value.EqualsNoCase(L"ShaderControlBooleans")) { unk64 = 0x15; return; }
    if (value.EqualsNoCase(L"EnvironmentMap")) { unk64 = 0x1a; return; }
    if (value.EqualsNoCase(L"ShadowPartitionMatrix")) { unk64 = 0x16; return; }
    if (value.EqualsNoCase(L"ShadowTexture_Primary")) { unk64 = 0x17; return; }
    if (value.EqualsNoCase(L"ShadowTexture_Secondary")) { unk64 = 0x18; return; }
    if (value.EqualsNoCase(L"ShadowData")) { unk64 = 0x19; return; }
    if (value.EqualsNoCase(L"CameraPosition")) { unk64 = 0x28; return; }
    if (value.EqualsNoCase(L"FBViewportRatios")) { unk64 = 0x30; return; }
    if (value.EqualsNoCase(L"SceneDepthTexture")) { unk64 = 0x31; return; }
    if (value.EqualsNoCase(L"ColorCurveTexture")) { unk64 = 0x32; return; }
    unk64 = value.EqualsNoCase(L"RemoteMaterialParams") ? 0x1f : 0;
}

// From src/Rendering/0x00509DA0_Graphics_MaterialInternalParamTemp_SetStage.cpp
// FUNCTION: 0x00509DA0
void Graphics::MaterialInternalParamTemp::SetStage(const void* value)
{
    stage = (unsigned short)reinterpret_cast<String*>(const_cast<void*>(value))->WideToLongSigned();
}

// From src/Rendering/0x00509DC0_Graphics_MaterialInternalParamTemp_SetSamplerName.cpp
// FUNCTION: 0x00509DC0
void Graphics::MaterialInternalParamTemp::SetSamplerName(const std::wstring& value)
{
    samplerName = value;
}

// From src/Rendering/0x0050A720_Graphics_MaterialInternalParamTemp_ReadAttributes.cpp
// FUNCTION: 0x0050A720
void Graphics::MaterialInternalParamTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            ((MaterialPassTemp*)this)->SetVertexShader(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Type") == 0) {
            SetName(MaterialBuilderName(std::wstring(attributes[i + 1])));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0) {
            SetStage(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0) {
            SetSamplerName(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Usage") == 0) {
            SetUsage(std::wstring(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// From src/Rendering/0x0050B360_Graphics_MaterialInternalParamTemp_CreateParam.cpp
// FUNCTION: 0x0050B360
Graphics::MaterialParam* Graphics::MaterialInternalParamTemp::CreateParam()
{
    MaterialParam* pMVar2;
    if (((ECBase::ECString*)&a)->EqualsNoCase(L"Texture")) {
        pMVar2 = Graphics::MaterialTextureParam::Create(&b, &samplerName.FUN_004C3AE0(), stage);
    }
    else { pMVar2 = CreateNonTexture(); }
    MaterialParam* r = pMVar2;
    if (r != 0) {
        r->usage = unk64;
    }
    return r;
}

// From src/Rendering/0x0050B4C0_Graphics_MaterialInternalParamTemp_Build.cpp
// FUNCTION: 0x0050B4C0
void Graphics::MaterialInternalParamTemp::Build()
{
    unk60 = CreateParam();
}
