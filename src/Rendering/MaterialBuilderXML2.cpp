// The material builder's source file (0x00508C10..0x0050D8F0):
// MaterialArtEffectTexture, MaterialBuilderXML2 and its element builders (the
// Temp classes), in the exe's order.
#include "PCH/GraphicsPCH.h"
#include "Math/MathEpsilon.h"
#include "Renderer/FrameBufferEffect.h"
#include "Graphics/TemplateShaderParamRef.h"
#include <wchar.h>
#include "Math/Vector4f.h"
#include "ECBase/ECString.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/XMLBuilderBase.h"
#include "XMLParser2/ExpatApi.h"
#include "Graphics/MaterialBuilderXML2.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialBuilderTemp.h"
#include "Graphics/MaterialTemp.h"
#include "Graphics/MaterialSemanticTemp.h"
#include "Graphics/MaterialLogicTemp.h"
#include "Graphics/MaterialLogicTestTemp.h"
#include "Graphics/MaterialTechniqueTemp.h"
#include "Graphics/MaterialPassTemp.h"
#include "Graphics/MaterialParamTemp.h"
#include "Graphics/MaterialInternalParamTemp.h"
#include "Graphics/MaterialEffectParamTemp.h"
#include "Graphics/MaterialRequiredStreamTemp.h"
#include "Graphics/MaterialEffectStageTemp.h"
#include "Graphics/MaterialParamSetTemp.h"
#include "Graphics/MaterialParamSetRef.h"
#include "Graphics/MaterialUnknownTemp.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialEffectPass.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtMatrix4x4f.h"
#include "Graphics/MaterialArtEffectTexture.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialParamRef.h"
#include "Graphics/MaterialParamVector4Array.h"
#include "Graphics/MaterialTextureParamRef.h"
#include "Graphics/TemplateShaderParam.h"
#include "Graphics/MaterialLogicBlock.h"
#include "ECBase/ECDynArrayOps.h"

namespace Math
{
struct Matrix4x4f;
struct Vector4f;
struct Color4f;
} // namespace Math

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// the address library's String: the engine's text-to-number helpers, called on
// an ECString

// the exe calls these vector members out of line (one folded body each:
// 0x0049D170 for 4-byte elements, 0x0040AB40 for strings). The 4-byte one's
// body is visible here, as the original unit's <vector> gave it, but not
// inlined: StartElement's cleanup-state stores land as in the exe only when the
// optimizer sees what push_back touches (an address passed to a call whose body
// is hidden counts as escaped; dev/compiler_tips.md). Why the original did not
// inline these in-class STL members is open (dev/2026-11-24-open-shims.md).
template <> inline __declspec(noinline) void std::vector<unsigned int>::push_back(const unsigned int &_Val)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}
namespace ECBase
{
} // namespace ECBase

// <windows.h> (through MaterialTechnique.h) maps FindResource to
// FindResourceW/A; the engine member is FindResource
#undef FindResource

namespace Renderer
{
FrameBufferEffect *__cdecl FindFrameBufferEffect(ECBase::ECString *name);
void __cdecl ProcessFBEffectRequests();
void QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file, const ECBase::ECString &effect);
} // namespace Renderer

namespace Graphics
{
class ShaderParamValue
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C(void *v);
};
} // namespace Graphics

// FUNCTION: 0x00508C10
Graphics::MaterialArtEffectTexture::MaterialArtEffectTexture()
{
}

// FUNCTION: 0x00508C80
Graphics::MaterialArtEffectTexture::~MaterialArtEffectTexture()
{
}

// FUNCTION: 0x00508CF0
void Graphics::MaterialArtEffectTexture::GetMemoryFootprint(int *bytes, int *extra)
{
    *bytes = 0x6c;
}

// FUNCTION: 0x00508D00
void Graphics::MaterialArtEffectTexture::SetEffectSource(const ECBase::ECString *effectName,
                                                         const ECBase::ECString *resourceName)
{
    this->effectName = *effectName;
    this->resourceName = *resourceName;
}

// FUNCTION: 0x00508D50 Graphics::MaterialBuilderTemp::~MaterialBuilderTemp

// FUNCTION: 0x00508D60
void Graphics::MaterialTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0)
        {
            SetName(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x00508E20
void Graphics::MaterialSemanticTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    const wchar_t **base = attributes;
    if (base[i] != 0)
    {
        do
        {
            const wchar_t **p = &base[i];
            if (_wcsicmp(*p, L"Name") == 0 || _wcsicmp(*p, L"ID") == 0)
            {
                SetName(ECBase::ECString(p[1]));
            }
            else if (_wcsicmp(*p, L"RenderClass") == 0)
            {
                SetRenderClass(const_cast<wchar_t *>(p[1]));
            }
            i += 2;
        } while (base[i] != 0);
    }
}

// FUNCTION: 0x00508F10
void Graphics::MaterialLogicTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"Note") == 0 || _wcsicmp(attributes[i], L"ID") == 0)
        {
            SetName(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x00508FD0
void Graphics::MaterialTechniqueTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0)
        {
            SetName(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x00509090
void Graphics::MaterialPassTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0)
        {
            SetName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"PixelShader") == 0)
        {
            SetPixelShader(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"VertexShader") == 0)
        {
            SetVertexShader(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"State") == 0)
        {
            SetState(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Effect") == 0)
        {
            // converted at the assignment, as for a const reference parameter (the
            // exe recomputes the temporary's address)
            effect = static_cast<const ECBase::ECString &>(attributes[i + 1]);
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x00509230
void Graphics::MaterialRequiredStreamTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    while (attributes[i] != 0)
    {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0)
        {
            SetName(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    }
}

// FUNCTION: 0x005092F0
void Graphics::MaterialEffectStageTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"id") == 0)
            name.Assign(attributes[i + 1]);
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x00509340
void Graphics::MaterialParamTemp::SetStage(const ECBase::ECString &value)
{
    stage = (unsigned short)((ECBase::ECString *)&value)->WideToLongSigned();
}

// FUNCTION: 0x00509360
void Graphics::MaterialParamTemp::SetSize(const ECBase::ECString &value)
{
    size = ((ECBase::ECString *)&value)->WideToLongSigned();
}

// FUNCTION: 0x00509380
void Graphics::MaterialParamTemp::SetSamplerName(const ECBase::ECString &value)
{
    samplerName = value;
}

// FUNCTION: 0x00509390
void Graphics::MaterialParamTemp::SetUsage(const ECBase::ECString &value)
{
    usage = value;
}

// FUNCTION: 0x005093A0
void Graphics::MaterialPassTemp::SetPixelShader(const ECBase::ECString &value)
{
    pixelShader = value;
}

// FUNCTION: 0x005093B0
void Graphics::MaterialParamTemp::SetMin(const ECBase::ECString &value)
{
    min = value;
}

// FUNCTION: 0x005093C0
void Graphics::MaterialParamTemp::SetMax(const ECBase::ECString &value)
{
    max = value;
}

// FUNCTION: 0x005093D0
void *Graphics::MaterialParamTemp::CreateArt()
{
    Graphics::MaterialArtParameter *result = 0;
    if (type.EqualsNoCase(L"Texture"))
    {
        result = new Graphics::MaterialArtTexture();
    }
    else if (type.EqualsNoCase(L"Float"))
    {
        result = new Graphics::MaterialArtFloat();
    }
    else if (type.EqualsNoCase(L"Vector4f") || type.EqualsNoCase(L"Vector4fArray"))
    {
        result = new Graphics::MaterialArtVector4f();
        static_cast<Graphics::MaterialArtVector4f *>(result)->count = size;
    }
    else if (type.EqualsNoCase(L"Matrix4x4f"))
    {
        result = new Graphics::MaterialArtMatrix4x4f();
    }
    else
    {
        return 0;
    }
    if (result != 0)
    {
        result->SetSamplerName(&samplerName);
        result->SetStage(stage);
        result->SetName(&name);
        result->SetDefault(&defaultValue);
        result->SetMin(&min);
        result->SetMax(&max);
        result->Validate();
    }
    return result;
}

// FUNCTION: 0x00509580
void Graphics::MaterialParamTemp::Build()
{
    void *created = CreateArt();
    art = (int)created;
}

// FUNCTION: 0x00509590
void Graphics::MaterialLogicTemp::AddTestFlags(unsigned int flags)
{
    testFlags |= flags;
}

// FUNCTION: 0x005095A0
void Graphics::MaterialLogicTestTemp::SetShaderModel(const ECBase::ECString &value)
{
    int r = ((ECBase::ECString *)&value)->WideToLong();
    if (r == 3)
    {
        testFlags = testFlags | 1;
        return;
    }
    if (r == 2)
    {
        testFlags = testFlags | 2;
        unsigned int v = testFlags;
        if (v & 0x1c)
        {
            testFlags = v & 0xffffffe3;
        }
    }
}

// FUNCTION: 0x005095E0
void Graphics::MaterialLogicTemp::SetTechnique(void *child)
{
    if (technique == 0)
    {
        technique = (MaterialTechniqueTemp *)child;
    }
}

// FUNCTION: 0x005095F0
Graphics::MaterialBuilderTemp::MaterialBuilderTemp(unsigned int kind)
{
    this->kind = kind;
}

// FUNCTION: 0x00509610
void Graphics::MaterialPassTemp::SetVertexShader(const ECBase::ECString &value)
{
    vertexShader = value;
}

// FUNCTION: 0x00509620
void Graphics::MaterialSemanticTemp::SetLogic(void *child)
{
    if (logic == 0)
    {
        logic = static_cast<MaterialLogicTemp *>(child);
    }
}

// FUNCTION: 0x00509630
void Graphics::MaterialSemanticTemp::Build()
{
    semantic = new MaterialSemantic();
    semantic->SetName(name);
    semantic->SetCategories(renderClass);
    if (logic)
    {
        MaterialLogicBlock *tree = logic->GetBlock();
        tree->Validate();
        semantic->SetTechniqueTree(tree);
    }
    semantic->SelectTechnique();
    semantic->Validate();
}

// FUNCTION: 0x005096E0
Graphics::MaterialSemanticTemp::~MaterialSemanticTemp()
{
    if (logic)
    {
        delete logic;
    }
}

// FUNCTION: 0x00509760
void Graphics::MaterialSemanticTemp::SetRenderClass(wchar_t *value)
{
    renderClass.Assign(value);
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
void Graphics::MaterialInternalParamTemp::SetUsage(const ECBase::ECString &value)
{
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"Projection"))
    {
        usage = 0x21;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ProjectionTrans"))
    {
        usage = 0x22;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"View"))
    {
        usage = 0x23;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ViewTrans"))
    {
        usage = 0x24;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ViewInv"))
    {
        usage = 0x25;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ViewInvTrans"))
    {
        usage = 0x26;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"Object"))
    {
        usage = 0x1;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ObjectTrans"))
    {
        usage = 0x2;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"Part"))
    {
        usage = 0x3;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"PartTrans"))
    {
        usage = 0x4;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"PartInv"))
    {
        usage = 0x5;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"PartInvTrans"))
    {
        usage = 0x6;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ModelViewProjection"))
    {
        usage = 0x7;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ModelViewProjectionTrans"))
    {
        usage = 0x8;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ModelView"))
    {
        usage = 0x9;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ModelViewTrans"))
    {
        usage = 0xa;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ModelViewInv"))
    {
        usage = 0xb;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ModelViewInvTrans"))
    {
        usage = 0xc;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ViewProjection"))
    {
        usage = 0x27;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"Billboard"))
    {
        usage = 0xd;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"BillboardTrans"))
    {
        usage = 0xe;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ApplicationTime"))
    {
        usage = 0x29;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"BonePalette"))
    {
        usage = 0x12;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"FocalPlane"))
    {
        usage = 0x2a;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"FrameTime"))
    {
        usage = 0x2b;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ExternalColor"))
    {
        usage = 0x10;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"FlipbookCoord"))
    {
        usage = 0xf;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"HeadBonePositionAndIndex"))
    {
        usage = 0x1e;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"SkyParameters"))
    {
        usage = 0x2c;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"CloudParameters"))
    {
        usage = 0x2d;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"FogParameters"))
    {
        usage = 0x2e;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"WaterFogParameters"))
    {
        usage = 0x2f;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"LightsArray"))
    {
        usage = 0x11;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"IrradianceParams"))
    {
        usage = 0x1b;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"SpeedTreeWindMatrices"))
    {
        usage = 0x1c;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"SpeedTreeWindLeafAngles"))
    {
        usage = 0x1d;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ShaderControlBooleans"))
    {
        usage = 0x15;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"EnvironmentMap"))
    {
        usage = 0x1a;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ShadowPartitionMatrix"))
    {
        usage = 0x16;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ShadowTexture_Primary"))
    {
        usage = 0x17;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ShadowTexture_Secondary"))
    {
        usage = 0x18;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ShadowData"))
    {
        usage = 0x19;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"CameraPosition"))
    {
        usage = 0x28;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"FBViewportRatios"))
    {
        usage = 0x30;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"SceneDepthTexture"))
    {
        usage = 0x31;
        return;
    }
    if (const_cast<ECBase::ECString &>(value).EqualsNoCase(L"ColorCurveTexture"))
    {
        usage = 0x32;
        return;
    }
    usage = const_cast<ECBase::ECString &>(value).EqualsNoCase(L"RemoteMaterialParams") ? 0x1f : 0;
}

// FUNCTION: 0x00509DA0
void Graphics::MaterialInternalParamTemp::SetStage(const ECBase::ECString &value)
{
    stage = (unsigned short)((ECBase::ECString *)&value)->WideToLongSigned();
}

// FUNCTION: 0x00509DC0
void Graphics::MaterialInternalParamTemp::SetSamplerName(const ECBase::ECString &value)
{
    samplerName = value;
}

// FUNCTION: 0x00509DD0
Graphics::MaterialEffectParamTemp::MaterialEffectParamTemp() : MaterialBuilderTemp(0x800)
{
    stage = 0xffff;
    param = 0;
    paramKind = 0x13;
    art = 0;
}

// FUNCTION: 0x00509EA0
Graphics::MaterialEffectParamTemp::~MaterialEffectParamTemp()
{
}

// FUNCTION: 0x00509F60
void Graphics::MaterialEffectParamTemp::SetEffectID(const ECBase::ECString &value)
{
    effectID = value;
}

// FUNCTION: 0x00509F70
void Graphics::MaterialEffectParamTemp::SetResourceID(const ECBase::ECString &value)
{
    resourceID = value;
}

// FUNCTION: 0x00509F80
void Graphics::MaterialEffectParamTemp::SetStage(const ECBase::ECString &value)
{
    unsigned short r = ((ECBase::ECString *)&value)->WideToLongSigned();
    stage = r;
}

// FUNCTION: 0x00509FA0
void Graphics::MaterialEffectParamTemp::SetSamplerName(const ECBase::ECString &value)
{
    samplerName = value;
}

// FUNCTION: 0x00509FB0
void Graphics::MaterialEffectParamTemp::Build()
{
    Renderer::FrameBufferEffect *fb = (Renderer::FrameBufferEffect *)Renderer::FindFrameBufferEffect(&effectID);
    if (fb == 0)
    {
        Renderer::QueueFBEffectRequest(0, effectName, effectID);
        Renderer::ProcessFBEffectRequests();
        fb = (Renderer::FrameBufferEffect *)Renderer::FindFrameBufferEffect(&effectID);
    }
    void *res = fb->FindResource(&resourceID);
    fb->SetEnabled(true);
    if (res != 0)
    {
        switch (*((int *)res + 1))
        {
        case 0:
        case 1: {
            MaterialArtEffectTexture *tex = new MaterialArtEffectTexture();
            art = (int)tex;
            tex->SetSamplerName(&samplerName);
            ((Graphics::MaterialArtParameter *)art)->SetStage(stage);
            ((Graphics::MaterialArtParameter *)art)->SetName(&name);
            ((MaterialArtEffectTexture *)art)->SetEffectSource(&effectID, &resourceID);
            goto done;
        }
        default:
            param = 0;
            return;
        case 3: {
            ShaderParamValue *sp = (ShaderParamValue *)TemplateShaderParamRef<float>::Create(&name);
            param = (int)sp;
            sp->vf2C(res);
            break;
        }
        case 4: {
            ShaderParamValue *sp = (ShaderParamValue *)TemplateShaderParamRef<Math::Vector4f>::Create(&name);
            param = (int)sp;
            sp->vf2C((char *)res + 0x2c);
            break;
        }
        }
    }
done:
    if (param != 0)
    {
        *(int *)(param + 0x20) = paramKind;
    }
}

// FUNCTION: 0x0050A140
void Graphics::MaterialParamSetTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    while (attributes[i] != 0)
    {
        if (_wcsicmp(attributes[i], L"Name") == 0)
        {
            name.Assign(attributes[i + 1]);
        }
        i += 2;
    }
}

// FUNCTION: 0x0050A190
Graphics::MaterialParamSetRef::MaterialParamSetRef() : MaterialBuilderTemp(0x2000)
{
}

// FUNCTION: 0x0050A1F0
Graphics::MaterialParamSetRef::~MaterialParamSetRef()
{
}

// FUNCTION: 0x0050A250
void Graphics::MaterialParamSetRef::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] != 0)
    {
        do
        {
            if (_wcsicmp(attributes[i], L"Ref") == 0)
            {
                name.Assign(attributes[i + 1]);
            }
            i += 2;
        } while (attributes[i] != 0);
    }
}

// FUNCTION: 0x0050A2A0
Graphics::MaterialLogicTestTemp::MaterialLogicTestTemp() : Graphics::MaterialBuilderTemp(0x200)
{
    testFlags = 0;
}

// FUNCTION: 0x0050A2E0
Graphics::MaterialEffectStageTemp::MaterialEffectStageTemp() : MaterialBuilderTemp(0x400)
{
}

// FUNCTION: 0x0050A340
Graphics::MaterialEffectStageTemp::~MaterialEffectStageTemp()
{
}

// FUNCTION: 0x0050A3C0
Graphics::MaterialRequiredStreamTemp::MaterialRequiredStreamTemp() : MaterialBuilderTemp(0x80)
{
}

// FUNCTION: 0x0050A420
Graphics::MaterialRequiredStreamTemp::~MaterialRequiredStreamTemp()
{
}

// folded in the exe with Graphics::MaterialPassTemp::SetPixelShader (0x005093A0)
void Graphics::MaterialParamTemp::SetDefault(const ECBase::ECString &value)
{
    defaultValue = value;
}

// folded in the exe with Graphics::MaterialPassTemp::SetPixelShader (0x005093A0)
void Graphics::MaterialEffectParamTemp::SetEffectName(const ECBase::ECString &value)
{
    effectName = value;
}

// folded in the exe with Graphics::MaterialPassTemp::SetVertexShader (0x00509610)
void Graphics::MaterialParamTemp::SetParamName(const ECBase::ECString &value)
{
    name = value;
}

// folded in the exe with Graphics::MaterialPassTemp::SetVertexShader (0x00509610)
void Graphics::MaterialEffectParamTemp::SetParamName(const ECBase::ECString &value)
{
    name = value;
}

// folded in the exe with Graphics::MaterialPassTemp::SetVertexShader (0x00509610)
void Graphics::MaterialInternalParamTemp::SetParamName(const ECBase::ECString &value)
{
    name = value;
}

// folded in the exe with Graphics::MaterialEffectParamTemp::SetEffectID (0x00509F60)
void Graphics::MaterialPassTemp::SetState(const ECBase::ECString &value)
{
    state = value;
}

// folded in the exe with Graphics::MaterialPassTemp::SetName (0x0050C500)
void Graphics::MaterialParamTemp::SetType(const ECBase::ECString &value)
{
    type = value;
}

// folded in the exe with Graphics::MaterialPassTemp::SetName (0x0050C500)
void Graphics::MaterialInternalParamTemp::SetType(const ECBase::ECString &value)
{
    type = value;
}

// FUNCTION: 0x0050A4A0
void Graphics::MaterialParamTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0)
        {
            SetParamName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Type") == 0)
        {
            SetType(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Default") == 0)
        {
            SetDefault(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0)
        {
            SetStage(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0)
        {
            SetSamplerName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Min") == 0)
        {
            SetMin(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Max") == 0)
        {
            SetMax(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Usage") == 0)
        {
            SetUsage(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Size") == 0)
        {
            SetSize(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x0050A720
void Graphics::MaterialInternalParamTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0)
        {
            SetParamName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Type") == 0)
        {
            SetType(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0)
        {
            SetStage(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0)
        {
            SetSamplerName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Usage") == 0)
        {
            SetUsage(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x0050A8C0
void Graphics::MaterialEffectParamTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    while (attributes[i] != 0)
    {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0)
        {
            SetParamName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0)
        {
            SetStage(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0)
        {
            SetSamplerName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"EffectName") == 0)
        {
            SetEffectName(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"EffectID") == 0)
        {
            SetEffectID(ECBase::ECString(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"ResourceID") == 0)
        {
            SetResourceID(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    }
}

// FUNCTION: 0x0050AA90
Graphics::MaterialParamTemp::MaterialParamTemp() : MaterialBuilderTemp(0x20)
{
    stage = 0xffff;
    size = 1;
    min.Assign(L"-10000");
    max.Assign(L"10000");
    defaultValue.Assign(L"");
    art = 0;
}

// FUNCTION: 0x0050AB90
Graphics::MaterialParamTemp::~MaterialParamTemp()
{
}

// FUNCTION: 0x0050AC40
int Graphics::MaterialParamTemp::GetParam()
{
    return art;
}

// FUNCTION: 0x0050AC70
Graphics::MaterialUnknownTemp::MaterialUnknownTemp() : MaterialBuilderTemp(0x100)
{
}

// FUNCTION: 0x0050AC90
Graphics::MaterialSemanticTemp::MaterialSemanticTemp() : MaterialBuilderTemp(2)
{
    semantic = 0;
    logic = 0;
}

// FUNCTION: 0x0050AD70 ECBase::ECDynArray<Graphics::MaterialBuilderTemp *>::At

// FUNCTION: 0x0050ADA0
void Graphics::MaterialLogicTestTemp::SetDetail(const ECBase::ECString &value)
{
    const wchar_t *string1 = value.c_str();
    if ((testFlags & 2) == 0)
    {
        if (_wcsicmp(string1, L"HIGH") == 0)
        {
            testFlags = testFlags | 4;
            return;
        }
        if (_wcsicmp(string1, L"MEDIUM") == 0)
        {
            testFlags = testFlags | 8;
            return;
        }
        if (_wcsicmp(string1, L"LOW") == 0)
        {
            testFlags = testFlags | 0x10;
        }
    }
}

// FUNCTION: 0x0050AE10
void Graphics::MaterialLogicTemp::Build()
{
    block = new MaterialLogicBlock();
    block->SetName(name);
    block->SetTestFlags(testFlags);
    unsigned n = data.size();
    for (unsigned i = 0; i < n; ++i)
    {
        MaterialLogicBlock *child = data[i]->GetBlock();
        block->AddChild(child);
    }
    if (technique)
    {
        MaterialTechnique *t = technique->GetTechnique();
        block->SetTechnique(t);
        t->Validate();
    }
}

// FUNCTION: 0x0050AF10
void Graphics::MaterialPassTemp::BuildPass()
{
    this->pass = new MaterialPass();
    this->pass->SetName(&name);
    // MaterialPass still declares its strings as std::wstring (the exe's are
    // ECStrings, same layout)
    this->pass->SetVertexShaderName(reinterpret_cast<const std::wstring &>(vertexShader));
    this->pass->SetPixelShaderName(reinterpret_cast<const std::wstring &>(pixelShader));
    this->pass->LoadStateBlock(reinterpret_cast<const std::wstring &>(state));
    this->pass->SetRequiredStreams(&requiredStreams);

    unsigned count = params.size();
    for (unsigned i = 0; i < count; ++i)
    {
        this->pass->AddParameter(params[i]);
    }

    count = internalParams.size();
    for (unsigned i = 0; i < count; ++i)
    {
        if (internalParams[i]->usage != 0)
            this->pass->AddBinding(internalParams[i]);
    }

    this->pass->Validate();
}

// FUNCTION: 0x0050B0C0
void Graphics::MaterialPassTemp::BuildEffectPass()
{
    MaterialEffectPass *effectPass = new MaterialEffectPass();
    effectPass->SetName(name);
    effectPass->LoadFrameBufferEffect(effect);
    unsigned n = effectStages.size();
    if (n != 0)
    {
        for (unsigned i = 0; i < n; ++i)
            effectPass->AddStage(effectStages[i]);
    }
    else
    {
        effectPass->AddAllStages();
    }
    effectPass->Load();
    pass = effectPass;
}

// FUNCTION: 0x0050B1E0
void Graphics::MaterialLogicTestTemp::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do
    {
        if (_wcsicmp(attributes[i], L"ShaderModel") == 0)
        {
            SetShaderModel(ECBase::ECString(attributes[i + 1]));
        }
        if (_wcsicmp(attributes[i], L"Detail") == 0)
        {
            SetDetail(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x0050B2C0
void Graphics::MaterialPassTemp::Build()
{
    if (effect.empty())
    {
        BuildPass();
        return;
    }
    BuildEffectPass();
}

// FUNCTION: 0x0050B2E0
void Graphics::MaterialTemp::Build()
{
    unsigned i;
    unsigned count;
    Material *o = handle.Get();
    o->SetName(name);
    count = semantics.size();
    for (i = 0; i < count; ++i)
    {
        MaterialSemantic *r = semantics[i]->GetSemantic();
        Material *o2 = handle.Get();
        o2->AddSemantic(r);
    }
}

// FUNCTION: 0x0050B360
Graphics::MaterialParam *Graphics::MaterialInternalParamTemp::CreateParam()
{
    MaterialParam *r;
    if (type.EqualsNoCase(L"Texture"))
    {
        r = Graphics::MaterialTextureParam::Create(&name, &samplerName.ToNarrow(), stage);
    }
    else if (type.EqualsNoCase(L"Matrix4x4f"))
    {
        r = Graphics::TemplateShaderParam<Math::Matrix4x4f>::Create(&name);
    }
    else if (type.EqualsNoCase(L"InternalDataReference"))
    {
        r = (MaterialParam *)Graphics::MaterialParamRef::Create(&name);
    }
    else if (type.EqualsNoCase(L"Float"))
    {
        r = Graphics::TemplateShaderParam<float>::Create(&name);
    }
    else if (type.EqualsNoCase(L"Color4f"))
    {
        r = Graphics::TemplateShaderParam<Math::Color4f>::Create(&name);
    }
    else if (type.EqualsNoCase(L"Vector4f"))
    {
        r = Graphics::TemplateShaderParam<Math::Vector4f>::Create(&name);
    }
    else if (type.EqualsNoCase(L"Vector4fArray"))
    {
        r = (MaterialParam *)Graphics::MaterialParamVector4Array::Create(&name);
    }
    else
    {
        r = 0;
    }
    if (r != 0)
    {
        r->usage = usage;
    }
    return r;
}

// FUNCTION: 0x0050B4C0
void Graphics::MaterialInternalParamTemp::Build()
{
    param = CreateParam();
}

// The map's value at a found iterator, or its default: emitted in this file for
// Map<unsigned int, void*> (its body is visible to MaterialPassTemp's AddParam
// and AddInternalParam below, as the exe's register use there shows).
// FUNCTION: 0x0050B4D0
template <> inline __declspec(noinline) void *&Map<unsigned int, void *>::ValueOrDefault(const Iterator &i)
{
    if (i.valid)
        return const_cast<void *&>(i.it->second);
    return defaultValue;
}

// FUNCTION: 0x0050B510
void *Graphics::MaterialBuilderXML2::FindParamSet(const wchar_t *name)
{
    for (ECBase::ECDynArray<MaterialBuilderTemp *>::iterator it = paramSets.begin(); it != paramSets.end(); ++it)
    {
        if (_wcsicmp(static_cast<MaterialParamSetTemp *>(*it)->name.c_str(), name) == 0)
            return *it;
    }
    return 0;
}

// FUNCTION: 0x0050B5A0 ECBase::ECDynArray<Graphics::MaterialBuilderTemp *>::Back

// FUNCTION: 0x0050B8C0
Graphics::MaterialTechniqueTemp::~MaterialTechniqueTemp()
{
    unsigned int n = passes.size();
    for (unsigned int i = 0; i < n; ++i)
    {
        delete passes[i];
    }
}

// FUNCTION: 0x0050BA70 ECBase::ECDynArray<void *>::RemoveAtSwap

// FUNCTION: 0x0050BB20
Graphics::MaterialLogicTemp::~MaterialLogicTemp()
{
    unsigned int i = data.size();
    while (i != 0)
    {
        --i;
        delete data[i];
        data[i] = 0;
    }
    data.Clear(false);
    if (technique != 0)
    {
        delete technique;
    }
}

// FUNCTION: 0x0050BC10
void Graphics::MaterialTechniqueTemp::Build()
{
    technique = new MaterialTechnique();
    // the technique's name setter is folded with
    // MaterialPass::SetVertexShaderName (0x00503980); MaterialTechnique.h still
    // declares the strings as std::wstring (the exe's are ECStrings, same layout)
    reinterpret_cast<MaterialPass *>(technique)->SetVertexShaderName(reinterpret_cast<const std::wstring &>(name));
    unsigned int count = passes.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        MaterialPassTemp *e = passes[i];
        technique->AddPass(e->GetPass());
        delete e;
    }
    passes.Clear(false);
    technique->Validate();
}

// FUNCTION: 0x0050BD10
void Graphics::MaterialPassTemp::AddRequiredStream(const ECBase::ECString &streamName)
{
    requiredStreams.push_back(streamName);
}

// IndexOf's body is visible here (one out-of-line COMDAT, 0x0063C4B0 for
// <unsigned int>): AddParam keeps the found parameter in a register across the
// call and passes a copy by address.

// The pass looks its parameters up by name id through a by-value helper: the id
// is stored in an argument slot and its address passed to TryFind in both
// branches.
static __forceinline Map<unsigned int, void *>::Iterator FindById(Map<unsigned int, void *> &map, unsigned int id)
{
    return map.TryFind(id);
}

// FUNCTION: 0x0050BD20
void Graphics::MaterialPassTemp::AddParam(Graphics::MaterialArtParameter *parameter, bool fromSet)
{
    if (parameter != 0)
    {
        if (fromSet)
        {
            FindById(paramsById, parameter->nameId);
            paramsById.entries.insert(std::pair<const unsigned int, void *>(parameter->nameId, parameter));
        }
        else
        {
            Map<unsigned int, void *>::Iterator found = FindById(paramsById, parameter->nameId);
            if (found.valid)
            {
                Graphics::MaterialArtParameter *obj =
                    (Graphics::MaterialArtParameter *)paramsById.ValueOrDefault(found);
                unsigned index = ((ECBase::ECDynArray<unsigned int> *)&params)->IndexOf((const unsigned int &)obj);
                ((ECBase::ECDynArray<void *> *)&params)->RemoveAtSwap(index);
                paramsById.entries.erase(*(Map<unsigned int, void *>::Tree::iterator *)&found.it);
                if (obj != 0)
                {
                    delete obj;
                }
            }
        }
        ((std::vector<unsigned int> &)params).push_back((const unsigned int &)parameter);
    }
}

// FUNCTION: 0x0050BE00
void Graphics::MaterialPassTemp::AddInternalParam(MaterialParam *parameter, bool fromSet)
{
    if (parameter != 0)
    {
        if (fromSet)
        {
            FindById(paramsById, parameter->nameId);
            paramsById.entries.insert(std::pair<const unsigned int, void *>(parameter->nameId, parameter));
        }
        else
        {
            Map<unsigned int, void *>::Iterator found = FindById(paramsById, parameter->nameId);
            if (found.valid)
            {
                MaterialParam *value = (MaterialParam *)paramsById.ValueOrDefault(found);
                unsigned int idx =
                    ((ECBase::ECDynArray<unsigned int> *)&internalParams)->IndexOf((const unsigned int &)value);
                ((ECBase::ECDynArray<void *> *)&internalParams)->RemoveAtSwap(idx);
                paramsById.entries.erase(*(Map<unsigned int, void *>::Tree::iterator *)&found.it);
                if (value != 0)
                {
                    delete value;
                }
            }
        }
        ((std::vector<unsigned int> &)internalParams).push_back((const unsigned int &)parameter);
    }
}

// FUNCTION: 0x0050BEE0
void Graphics::MaterialPassTemp::AddEffectStage(const ECBase::ECString &stage)
{
    effectStages.push_back(stage);
}

// FUNCTION: 0x0050BEF0
void Graphics::MaterialParamSetTemp::CreateInternalParams(ECBase::ECDynArray<void *> *out)
{
    for (ECBase::ECDynArray<MaterialBuilderTemp *>::iterator it = internalParams.begin(); it != internalParams.end();
         ++it)
    {
        out->push_back(((MaterialInternalParamTemp *)*it)->CreateParam());
    }
}

// FUNCTION: 0x0050BFB0
void Graphics::MaterialParamSetTemp::CreateParams(ECBase::ECDynArray<void *> *out)
{
    for (ECBase::ECDynArray<MaterialBuilderTemp *>::iterator it = artParams.begin(); it != artParams.end(); ++it)
    {
        out->push_back(((MaterialParamTemp *)*it)->CreateArt());
    }
}

// FUNCTION: 0x0050C070
Graphics::MaterialLogicTemp::MaterialLogicTemp() : Graphics::MaterialBuilderTemp(4)
{
    testFlags = 0;
    block = 0;
    technique = 0;
}

// FUNCTION: 0x0050C100
Graphics::MaterialTechniqueTemp::MaterialTechniqueTemp() : MaterialBuilderTemp(8), passes(0)
{
    technique = 0;
}

// FUNCTION: 0x0050C170
void Graphics::MaterialTemp::AddSemantic(unsigned int child)
{
    if (child != 0)
    {
        semantics.push_back(reinterpret_cast<MaterialSemanticTemp *const &>(child));
    }
}

// FUNCTION: 0x0050C190
Graphics::MaterialTemp::~MaterialTemp()
{
    unsigned int i = semantics.size();
    while (i != 0)
    {
        --i;
        delete semantics[i];
        semantics[i] = 0;
    }
    semantics.Clear(false);
}

// FUNCTION: 0x0050C280
inline void Graphics::MaterialTemp::SetName(const ECBase::ECString &n)
{
    name = n;
}

// FUNCTION: 0x0050C290
Graphics::MaterialParamSetTemp::MaterialParamSetTemp() : MaterialBuilderTemp(0x1000)
{
}

// FUNCTION: 0x0050C310
Graphics::MaterialParamSetTemp::~MaterialParamSetTemp()
{
    MaterialBuilderTemp **last;
    MaterialBuilderTemp **first;
    artParams.GetRange(&first, &last);
    MaterialBuilderTemp **p = *(MaterialBuilderTemp * *volatile *)&first;
    MaterialBuilderTemp **end = last;
    for (; p < end; ++p)
    {
        delete *p;
    }
    artParams.Clear(false);
}

// FUNCTION: 0x0050C3D0
void Graphics::MaterialTechniqueTemp::AddPass(unsigned int child)
{
    passes.push_back(reinterpret_cast<MaterialPassTemp *const &>(child));
}

// FUNCTION: 0x0050C3E0
void Graphics::MaterialParamSetTemp::AddInternalParam(unsigned int child)
{
    internalParams.push_back(reinterpret_cast<MaterialBuilderTemp *const &>(child));
}

// FUNCTION: 0x0050C3F0
Graphics::MaterialPassTemp::MaterialPassTemp()
    : MaterialBuilderTemp(0x10), params(0), internalParams(0), requiredStreams(0), effectStages(0)
{
    pass = 0;
}

// the address library's MaterialBuilderTemp::SetName: one folded body for every
// builder whose name is at +8
// FUNCTION: 0x0050C500
inline void Graphics::MaterialPassTemp::SetName(const ECBase::ECString &name)
{
    this->name = name;
}

// FUNCTION: 0x0050C510
Graphics::MaterialPassTemp::~MaterialPassTemp()
{
}

// FUNCTION: 0x0050C670
Graphics::MaterialBuilderXML2::MaterialBuilderXML2(XMLParser2::IXMLParser *source)
    : material(0), built(false), stack(0), reuseMaterial(false), inMeta(false), paramSets(0)
{
    parser = (void *)source->GetExpatParser();
    XML_ParserReset(parser, 0);
    XML_SetUserData(parser, this);
    XML_SetElementHandler(parser, XMLParser2::XMLBuilderBase::StartElementCallback,
                          XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(parser, XMLParser2::XMLBuilderBase::CharacterDataCallback);
}

// FUNCTION: 0x0050C740
Graphics::MaterialBuilderXML2::~MaterialBuilderXML2()
{
    paramSets.DeleteAll(false);
}

// FUNCTION: 0x0050C7E0
void Graphics::MaterialBuilderXML2::EndElement(unsigned short *name)
{
    MaterialBuilderXML2 *self = this;
    if (!_wcsicmp((const wchar_t *)name, L"Meta"))
    {
        inMeta = false;
        return;
    }
    MaterialBuilderTemp *child = stack[stack.size() - 1];
    if (child->GetKind() & 1)
    {
        child->Build();
        if (!reuseMaterial)
        {
            material = static_cast<MaterialTemp *>(child)->GetMaterial();
        }
        delete child;
        built = true;
        goto finish;
    }
    if (child->GetKind() & 2)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 1)
            ((MaterialTemp *)parent)->AddSemantic((unsigned)child);
        else
            goto discard;
        goto finish;
    }
    if (child->GetKind() & 4)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 2)
            ((MaterialSemanticTemp *)parent)->SetLogic(child);
        else if (parent->GetKind() & 4)
            ((MaterialLogicTemp *)parent)->AddPass((unsigned)child);
        else
            goto discard;
        goto finish;
    }
    if (child->GetKind() & 0x200)
    {
        child->Build();
        {
            MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
            if (parent->GetKind() & 4)
                ((MaterialLogicTemp *)parent)
                    ->AddTestFlags(static_cast<MaterialLogicTestTemp *>(child)->GetTestFlags());
        }
    discard:
        _ReadWriteBarrier();
        delete child;
        goto finish;
    }
    if (child->GetKind() & 8)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 4)
            ((MaterialLogicTemp *)parent)->SetTechnique(child);
        else
            delete child;
        goto finish;
    }
    if (child->GetKind() & 16)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 8)
            ((MaterialTechniqueTemp *)parent)->AddPass((unsigned)child);
        else
            delete child;
        goto finish;
    }
    if (child->GetKind() & 32)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 16)
        {
            if (((MaterialParamTemp *)child)->GetParam())
            {
                ((MaterialPassTemp *)parent)
                    ->AddParam((MaterialArtParameter *)((MaterialParamTemp *)child)->GetParam(), false);
                delete child;
            }
            else
                goto discard;
        }
        else if (parent->GetKind() & 0x1000)
            ((MaterialTechniqueTemp *)parent)->MaterialTechniqueTemp::AddPass((unsigned)child);
        else
            goto discard;
        goto finish;
    }
    if (child->GetKind() & 64)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 16)
        {
            if (((MaterialInternalParamTemp *)child)->GetParam())
            {
                ((MaterialPassTemp *)parent)
                    ->AddInternalParam((MaterialParam *)((MaterialInternalParamTemp *)child)->GetParam(), false);
                delete child;
            }
            else
                goto discard;
        }
        else if (parent->GetKind() & 0x1000)
            ((MaterialParamSetTemp *)parent)->AddInternalParam((unsigned)child);
        else
            goto discard;
        goto finish;
    }
    if (child->GetKind() & 0x800)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 16)
        {
            MaterialParam *p = static_cast<MaterialEffectParamTemp *>(child)->GetParam();
            MaterialArtParameter *q = (MaterialArtParameter *)((MaterialEffectParamTemp *)child)->art;
            if (p)
                ((MaterialPassTemp *)parent)->AddInternalParam((MaterialParam *)p, false);
            if (q)
                ((MaterialPassTemp *)parent)->AddParam(q, false);
            delete child;
        }
        goto finish;
    }
    if (child->GetKind() & 0x80)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 16)
            ((MaterialPassTemp *)parent)
                ->AddRequiredStream(*static_cast<MaterialRequiredStreamTemp *>(child)->GetName());
        delete child;
        goto finish;
    }
    if (child->GetKind() & 0x400)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 16)
            ((MaterialPassTemp *)parent)->AddEffectStage(static_cast<MaterialEffectStageTemp *>(child)->name);
        delete child;
        goto finish;
    }
    if (child->GetKind() & 0x1000)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 1)
        {
            MaterialBuilderTemp *entry = child;
            paramSets.push_back(entry);
        }
        goto finish;
    }
    if (child->GetKind() & 0x2000)
    {
        child->Build();
        MaterialBuilderTemp *parent = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 2));
        if (parent->GetKind() & 16)
        {
            MaterialParamSetTemp *set =
                (MaterialParamSetTemp *)self->FindParamSet(((ECBase::ECString *)((char *)child + 8))->c_str());
            if (set)
            {
                ECBase::ECDynArray<void *> internal(0);
                set->CreateInternalParams(&internal);
                for (ECBase::ECDynArray<void *>::const_iterator it =
                         static_cast<const ECBase::ECDynArray<void *> &>(internal).begin();
                     it != static_cast<const ECBase::ECDynArray<void *> &>(internal).end(); ++it)
                    ((MaterialPassTemp *)parent)->AddInternalParam((MaterialParam *)*it, true);
                ECBase::ECDynArray<void *> params(0);
                set->CreateParams(&params);
                for (ECBase::ECDynArray<void *>::const_iterator it =
                         static_cast<const ECBase::ECDynArray<void *> &>(params).begin();
                     it != static_cast<const ECBase::ECDynArray<void *> &>(params).end(); ++it)
                    ((MaterialPassTemp *)parent)->AddParam((MaterialArtParameter *)*it, true);
            }
        }
        delete child;
        goto finish;
    }
    {
        child = *static_cast<MaterialBuilderTemp **>(stack.At(stack.size() - 1));
        child->Build();
        delete child;
    }
finish:
    stack.RemoveAt(stack.size() - 1);
}

// FUNCTION: 0x0050CF00
inline Multithreading::SynchSafePointer<Graphics::Material> Graphics::MaterialBuilderXML2::TakeResult()
{
    if (!built)
        return Multithreading::SynchSafePointer<Material>(0);
    if (material.target != 0)
        material.Get()->Validate();
    Multithreading::SynchSafePointer<Material> result(material);
    built = false;
    material = (Material *)0;
    return result;
}

// FUNCTION: 0x0050CFC0
Graphics::MaterialTemp::MaterialTemp(Multithreading::SynchSafePointer<Material> material)
    : MaterialBuilderTemp(1), semantics(0), name(), handle(0)
{
    handle = material;
}

// FUNCTION: 0x0050D070
inline Multithreading::SynchSafePointer<Graphics::Material> Graphics::MaterialTemp::GetMaterial()
{
    return handle;
}

// FUNCTION: 0x0050D090
void Graphics::MaterialBuilderXML2::StartElement(unsigned short *name, unsigned short **attrs)
{
    if (!_wcsicmp((const wchar_t *)name, L"Meta"))
    {
        inMeta = true;
        return;
    }
    if (!_wcsicmp((const wchar_t *)name, L"Material"))
    {
        if (stack.size())
            return;
        paramSets.DeleteAll(false);
        if (reuseMaterial)
            stack.Add(new MaterialTemp(material));
        else
            stack.Add(new MaterialTemp(Multithreading::SynchSafePointer<Material>(new Material)));
    }
    else if (!_wcsicmp((const wchar_t *)name, L"Semantic"))
    {
        if (!stack.size())
            return;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 1)
            stack.Add(new MaterialSemanticTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"Logic"))
    {
        if (!stack.size())
            return;
        MaterialBuilderTemp *parent = *(MaterialBuilderTemp **)stack.At(stack.size() - 1);
        if ((parent->GetKind() & 2) || (parent->GetKind() & 4))
            stack.Add(new MaterialLogicTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"LogicTest"))
    {
        if (!stack.size())
            return;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 4)
            stack.Add(new MaterialLogicTestTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"Technique"))
    {
        if (!stack.size())
            return;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 4)
            stack.Add(new MaterialTechniqueTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"Pass"))
    {
        if (!stack.size())
            return;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 8)
            stack.Add(new MaterialPassTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"Parameter") || !_wcsicmp((const wchar_t *)name, L"ArtParameter"))
    {
        if (!stack.size())
            return;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 0x1010)
            stack.Add(new MaterialParamTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"InternalParameter"))
    {
        if (!stack.size())
            return;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 0x1010)
            stack.Add(new MaterialInternalParamTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"EffectParameter"))
    {
        if (!stack.size())
            return;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 0x10)
            stack.Add(new MaterialEffectParamTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"RequiredStreamData"))
    {
        if (!stack.size())
            return;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 0x10)
            stack.Add(new MaterialRequiredStreamTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"Stage"))
    {
        if (!stack.size())
            goto read;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 0x10)
            stack.Add(new MaterialEffectStageTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"ParameterSet"))
    {
        if (!stack.size())
            goto read;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 1)
            stack.Add(new MaterialParamSetTemp);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else if (!_wcsicmp((const wchar_t *)name, L"ParameterSetRef"))
    {
        if (!stack.size())
            goto read;
        if ((*(MaterialBuilderTemp **)stack.At(stack.size() - 1))->GetKind() & 0x10)
            stack.Add(new MaterialParamSetRef);
        else
            stack.Add(new MaterialUnknownTemp);
    }
    else
    {
        stack.Add(new MaterialUnknownTemp);
    }
read:
    stack.Back()->ReadAttributes((const wchar_t **)attrs);
}

// folded in the exe with Stub::GetAddress_0x5C (0x0054F890, annotated on Object::GetRenderableNodes)
const ECBase::ECString *Graphics::MaterialPassTemp::GetState()
{
    return &state;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void Graphics::MaterialBuilderXML2::CharacterData(wchar_t const *, int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::MaterialEffectStageTemp::Build()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::MaterialLogicTestTemp::Build()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::MaterialParamSetRef::Build()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::MaterialParamSetTemp::Build()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::MaterialRequiredStreamTemp::Build()
{
}

// folded in the exe with Stub::GetAddress_0x8 (0x004F9390)
ECBase::ECString const *Graphics::MaterialPassTemp::GetName()
{
    return &name;
}

// folded in the exe with Stub::GetAddress_0x8 (0x004F9390)
ECBase::ECString const *Graphics::MaterialRequiredStreamTemp::GetName()
{
    return &name;
}

// folded in the exe with Stub::GetAddress_0x8 (0x004F9390)
ECBase::ECString const *Graphics::MaterialSemanticTemp::GetName()
{
    return &name;
}

// folded in the exe with Stub::GetAddress_0x8 (0x004F9390)
ECBase::ECString const *Graphics::MaterialTechniqueTemp::GetName()
{
    return &name;
}

// folded in the exe with Stub::GetDword_0x34 (0x00A53690)
Graphics::MaterialTechnique *Graphics::MaterialTechniqueTemp::GetTechnique()
{
    return technique;
}

// folded in the exe with Stub::GetDword_0x8 (0x007B51E0)
unsigned int Graphics::MaterialLogicTestTemp::GetTestFlags()
{
    return testFlags;
}

// folded in the exe with Stub::GetAddress_0x8 (0x004F9390)
ECBase::ECString const *Graphics::MaterialLogicTemp::GetName()
{
    return &name;
}

// folded in the exe with Stub::GetDword_0x38 (0x00870300)
Graphics::MaterialLogicBlock *Graphics::MaterialLogicTemp::GetBlock()
{
    return block;
}

// folded in the exe with Graphics::MaterialTechniqueTemp::AddPass (0x0050C3D0)
void Graphics::MaterialLogicTemp::AddPass(unsigned int child)
{
    data.push_back(reinterpret_cast<MaterialLogicTemp *const &>(child));
}

// folded in the exe with Graphics::MaterialPassTemp::SetName (0x0050C500)
void Graphics::MaterialLogicTemp::SetName(const ECBase::ECString &value)
{
    name = value;
}

// folded in the exe with Graphics::MaterialPassTemp::SetName (0x0050C500)
void Graphics::MaterialRequiredStreamTemp::SetName(const ECBase::ECString &value)
{
    name = value;
}

// folded in the exe with Graphics::MaterialPassTemp::SetName (0x0050C500)
void Graphics::MaterialSemanticTemp::SetName(const ECBase::ECString &value)
{
    name = value;
}

// folded in the exe with Graphics::MaterialPassTemp::SetName (0x0050C500)
void Graphics::MaterialTechniqueTemp::SetName(const ECBase::ECString &value)
{
    name = value;
}

// folded in the exe with 0x00A11390
ECBase::ECString *Graphics::MaterialPassTemp::vf14()
{
    return &vertexShader;
}

// folded in the exe with 0x00A11390
ECBase::ECString *Graphics::MaterialSemanticTemp::vf14()
{
    return &renderClass;
}

// folded in the exe with 0x00424040
Graphics::MaterialSemantic *Graphics::MaterialSemanticTemp::GetSemantic()
{
    return semantic;
}

// FUNCTION: 0x0096CDA0
Graphics::MaterialParam *Graphics::MaterialEffectParamTemp::GetParam()
{
    return reinterpret_cast<MaterialParam *>(param);
}
