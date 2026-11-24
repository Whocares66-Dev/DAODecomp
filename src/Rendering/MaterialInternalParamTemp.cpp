#include "Graphics/MaterialInternalParamTemp.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialParamRef.h"
#include "Graphics/MaterialParamVector4Array.h"
#include "Graphics/TemplateShaderParam.h"

namespace Math { struct Matrix4x4f; struct Vector4f; struct Color4f; }

// the address library's String: the engine's text-to-number helpers (0x004C0A10 WideToLongSigned), called on an ECString
class String {
public:
    int WideToLongSigned();
};
int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Graphics {
// no header of its own yet (its slots are in MaterialParam.h's comments)
class MaterialTextureParam : public MaterialParam {
public:
    static MaterialTextureParam* Create(void* name, void* samplerName, unsigned short stage);  // 0x00510660
};
}

// FUNCTION: 0x00509770
Graphics::MaterialInternalParamTemp::MaterialInternalParamTemp() : MaterialBuilderTemp(0x40)
{
    stage = 0xffff;
    param = 0;
}

// FUNCTION: 0x005097F0
int Graphics::MaterialInternalParamTemp::GetParam()
{
    return (int)param;
}

// FUNCTION: 0x00509800
Graphics::MaterialInternalParamTemp::~MaterialInternalParamTemp()
{
}

// FUNCTION: 0x00509870
void Graphics::MaterialInternalParamTemp::SetUsage(const ECBase::ECString& value)
{
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"Projection")) { usage = 0x21; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ProjectionTrans")) { usage = 0x22; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"View")) { usage = 0x23; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ViewTrans")) { usage = 0x24; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ViewInv")) { usage = 0x25; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ViewInvTrans")) { usage = 0x26; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"Object")) { usage = 0x1; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ObjectTrans")) { usage = 0x2; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"Part")) { usage = 0x3; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"PartTrans")) { usage = 0x4; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"PartInv")) { usage = 0x5; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"PartInvTrans")) { usage = 0x6; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ModelViewProjection")) { usage = 0x7; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ModelViewProjectionTrans")) { usage = 0x8; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ModelView")) { usage = 0x9; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ModelViewTrans")) { usage = 0xa; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ModelViewInv")) { usage = 0xb; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ModelViewInvTrans")) { usage = 0xc; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ViewProjection")) { usage = 0x27; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"Billboard")) { usage = 0xd; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"BillboardTrans")) { usage = 0xe; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ApplicationTime")) { usage = 0x29; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"BonePalette")) { usage = 0x12; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"FocalPlane")) { usage = 0x2a; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"FrameTime")) { usage = 0x2b; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ExternalColor")) { usage = 0x10; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"FlipbookCoord")) { usage = 0xf; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"HeadBonePositionAndIndex")) { usage = 0x1e; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"SkyParameters")) { usage = 0x2c; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"CloudParameters")) { usage = 0x2d; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"FogParameters")) { usage = 0x2e; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"WaterFogParameters")) { usage = 0x2f; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"LightsArray")) { usage = 0x11; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"IrradianceParams")) { usage = 0x1b; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"SpeedTreeWindMatrices")) { usage = 0x1c; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"SpeedTreeWindLeafAngles")) { usage = 0x1d; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ShaderControlBooleans")) { usage = 0x15; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"EnvironmentMap")) { usage = 0x1a; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ShadowPartitionMatrix")) { usage = 0x16; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ShadowTexture_Primary")) { usage = 0x17; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ShadowTexture_Secondary")) { usage = 0x18; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ShadowData")) { usage = 0x19; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"CameraPosition")) { usage = 0x28; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"FBViewportRatios")) { usage = 0x30; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"SceneDepthTexture")) { usage = 0x31; return; }
    if (const_cast<ECBase::ECString&>(value).EqualsNoCase(L"ColorCurveTexture")) { usage = 0x32; return; }
    usage = const_cast<ECBase::ECString&>(value).EqualsNoCase(L"RemoteMaterialParams") ? 0x1f : 0;
}

// From src/Rendering/0x00509DA0_Graphics_MaterialInternalParamTemp_SetStage.cpp
// FUNCTION: 0x00509DA0
void Graphics::MaterialInternalParamTemp::SetStage(const ECBase::ECString& value)
{
    stage = (unsigned short)((String*)&value)->WideToLongSigned();
}

// FUNCTION: 0x00509DC0
void Graphics::MaterialInternalParamTemp::SetSamplerName(const ECBase::ECString& value)
{
    samplerName = value;
}

// FUNCTION: 0x0050A720
void Graphics::MaterialInternalParamTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetParamName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Type") == 0) {
            SetName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0) {
            SetStage(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0) {
            SetSamplerName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Usage") == 0) {
            SetUsage(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x0050B360
Graphics::MaterialParam* Graphics::MaterialInternalParamTemp::CreateParam()
{
    MaterialParam* r;
    if (type.EqualsNoCase(L"Texture")) {
        r = Graphics::MaterialTextureParam::Create(&name, &samplerName.ToNarrow(), stage);
    } else if (type.EqualsNoCase(L"Matrix4x4f")) {
        r = Graphics::TemplateShaderParam<Math::Matrix4x4f>::Create(&name);
    } else if (type.EqualsNoCase(L"InternalDataReference")) {
        r = (MaterialParam*)Graphics::MaterialParamRef::Create(&name);
    } else if (type.EqualsNoCase(L"Float")) {
        r = Graphics::TemplateShaderParam<float>::Create(&name);
    } else if (type.EqualsNoCase(L"Color4f")) {
        r = Graphics::TemplateShaderParam<Math::Color4f>::Create(&name);
    } else if (type.EqualsNoCase(L"Vector4f")) {
        r = Graphics::TemplateShaderParam<Math::Vector4f>::Create(&name);
    } else if (type.EqualsNoCase(L"Vector4fArray")) {
        r = (MaterialParam*)Graphics::MaterialParamVector4Array::Create(&name);
    } else {
        r = 0;
    }
    if (r != 0) {
        r->usage = usage;
    }
    return r;
}

// FUNCTION: 0x0050B4C0
void Graphics::MaterialInternalParamTemp::Build()
{
    param = CreateParam();
}
