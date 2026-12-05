// The original translation unit of the object 0x004F93A0..0x004FBB30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#define Core FrameBufferCore
#include "Graphics/MaterialState.h"
#include "Graphics/MaterialVertexShader.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/GraphicsDriver.h"
#include "G2DA.h"
#include <vector>
// The legacy effects header carries private dependency stand-ins that conflict
// with the consolidated Graphics class and the standard library.
#include "Graphics/MaterialStateEntry.h"
#include "dao_vc8_intrin.h"
#include <intrin.h>
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "ECBase/ECString.h"
#include "Math/Matrix4x4f.h"
#include "Math/Float4.h"
#include "Renderer/RenderContext.h"
#include "Renderer/FBFloat32Resource.h"
#include "Graphics.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/ISceneInstance.h"
#include "Renderer/LightState.h"
#include "Graphics/MaterialParam.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/ShadowMaps/Partition.h"
#include "Renderer/FrameBufferEffects.h"
#include "GraphicsStructures/Object.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/SynchSafePointerListBase.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"
#include "Graphics/Texture.h"
#include "TexManager/TextureManager.h"
#include "Graphics/MaterialArtParameter.h"
#include "Graphics/MaterialArtTexture.h"
#include "Graphics/MaterialArtVector4f.h"
#include "Graphics/MaterialArtFloat.h"
#include "Graphics/MaterialArtMatrix4x4f.h"
#include "Math/VectorUA4f.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
#include "Graphics/MaterialObjectBuilderXML2.h"
#include "Resources.h"
#include "Graphics/MaterialManager.h"
#undef Core

extern "C" int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);

extern "C" void *__cdecl memcpy(void *dst, const void *src, size_t count);

extern "C" wchar_t *__cdecl wcstok(wchar_t *string, const wchar_t *delimiters);

void __cdecl _invalid_parameter_noinfo();

extern float g_sceneFocalPlane;

struct ColorValue
{
    float x, y, z, w;
};

namespace Renderer
{
namespace ShadowMaps
{
void *__cdecl GetCurrentPartition();

struct ShaderBuffer;

extern ShaderBuffer s_shaderBuffer;

} // namespace ShadowMaps
} // namespace Renderer

namespace GraphicsStructures
{
class SpeedTreeInstance;

} // namespace GraphicsStructures

namespace SpeedTree
{
void __cdecl GetInstanceLeafAngles(GraphicsStructures::SpeedTreeInstance *instance, void **outData,
                                   unsigned int *outSize);

void __cdecl GetInstanceWindMatrices(void *instance, void **outData, unsigned int *outSize);

} // namespace SpeedTree
extern unsigned char g_depthPassColorWrite;

namespace Renderer
{
namespace ShadowMaps
{
void *__cdecl GetNearPartition();

void *__cdecl GetFarPartition();

} // namespace ShadowMaps
void *__cdecl GetPreallocatedResource(int index);

void *__cdecl GetColorCurveTextureRef();

} // namespace Renderer

namespace std
{
template __declspec(noinline) void vector<Math::Float4>::resize(size_type count);

template __declspec(noinline) void vector<Graphics::MaterialSamplerState>::resize(size_type count);

} // namespace std
template <> ECBase::ECDynArray<Graphics::MaterialSamplerState>::ECDynArray(unsigned int count);

struct __declspec(align(16)) MatrixStorage
{
    Math::Float4 row0, row1, row2, row3;
};

// From src/Rendering/0x004F85D0_Graphics_ProvideMatrixParameter.cpp
// FUNCTION: 0x004F85D0
bool __cdecl Graphics::ProvideMatrixParameter(int usageId, void *renderContext, void *parameter, int arg4)
{
    bool bl = false;
    MatrixStorage local350Value;
    Math::Matrix4x4f &local350 = *(Math::Matrix4x4f *)&local350Value;
    MatrixStorage local290Value;
    Math::Matrix4x4f &local290 = *(Math::Matrix4x4f *)&local290Value;
    MatrixStorage tempsValue[9];
    Math::Matrix4x4f *temps = (Math::Matrix4x4f *)tempsValue;
    MatrixStorage local2d0Value;
    Math::Matrix4x4f &local2d0 = *(Math::Matrix4x4f *)&local2d0Value;
    MatrixStorage local310Value;
    Math::Matrix4x4f &local310 = *(Math::Matrix4x4f *)&local310Value;

    switch (usageId)
    {
    case 0x22:
        bl = true;
    case 0x21:
        local350 = *(Math::Matrix4x4f *)renderContext;
        break;
    case 0x24:
        bl = true;
    case 0x23:
        local350 = *(Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix();
        break;
    case 0x26:
        bl = true;
    case 0x25:
        local350 = *(Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix();
        local350 = *(Math::Matrix4x4f *)local350.InverseRigid((float *)&temps[3]);
        break;
    case 2:
        bl = true;
    case 1:
        local350 = *(Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->objectMatrix;
        break;
    case 4:
        bl = true;
    case 3:
        local350 = *(Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->partMatrix;
        break;
    case 6:
        bl = true;
    case 5:
        local350 = *(Math::Matrix4x4f *)((Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->partMatrix)
                        ->InverseRigid((float *)&temps[8]);
        break;
    case 8:
        bl = true;
    case 7:
        local350 = *Math::Matrix4x4f::Multiply(
            &temps[0],
            Math::Matrix4x4f::Multiply(&temps[5], (Math::Matrix4x4f *)renderContext,
                                       (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix()),
            (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->partMatrix);
        break;
    case 10:
        bl = true;
    case 9:
        local350 = *Math::Matrix4x4f::Multiply(
            &temps[7], (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix(),
            (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->partMatrix);
        break;
    case 12:
        bl = true;
    case 11:
        local350 = *(Math::Matrix4x4f *)Math::Matrix4x4f::Multiply(
                        &temps[2], (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix(),
                        (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->partMatrix)
                        ->InverseRigid((float *)&temps[1]);
        break;
    case 0x27:
        local350 = *Math::Matrix4x4f::Multiply(
            &temps[4], (Math::Matrix4x4f *)renderContext,
            (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix());
        break;
    case 14:
        bl = true;
    case 13:
        local2d0 = *Math::Matrix4x4f::Multiply(
            &temps[6], (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix(),
            (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->partMatrix);
        local310 = *(Math::Matrix4x4f *)Math::Matrix4x4f::GetIdentity();
        local310.row0.w = local2d0.row0.w;
        local310.row1.w = local2d0.row1.w;
        local310.row2.w = local2d0.row2.w;
        local350 = *Math::Matrix4x4f::Multiply(&local290, (Math::Matrix4x4f *)renderContext, &local310);
        break;
    case 0x13:
        local350 = *(Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetCurrentShaderParam();
        break;
    default:
        return false;
    }
    if (bl)
    {
        Math::Matrix4x4f *t = local350.Transpose(&local290);
        *(__m128 *)&local350.row0 = *(__m128 *)&t->row0;
        *(__m128 *)&local350.row1 = *(__m128 *)&t->row1;
        *(__m128 *)&local350.row2 = *(__m128 *)&t->row2;
        *(__m128 *)&local350.row3 = *(__m128 *)&t->row3;
    }
    static_cast<Graphics::MaterialParam *>(parameter)->SetValue(&local350, 0x40, (void *)arg4);
    return true;
}

extern bool g_forceSimplePixelShader;

extern bool g_materialGlobalFlag;

namespace Multithreading
{
unsigned int GetCurrentThreadId();

} // namespace Multithreading
extern unsigned int g_graphicsThreadId;

extern bool g_multiProcessorMode;

extern __m128 g_fogOverrideColor;

extern float g_fogOverrideIntensity;

extern float g_fogOverrideCap;

extern float g_fogOverrideZenith;

__forceinline float *ConstAt0(std::vector<Math::Float4> &v)
{
    ECBase::ECDynArray<Math::Float4> &a = static_cast<ECBase::ECDynArray<Math::Float4> &>(v);
    if (a.RawFirst() == 0 || a.RawLast() - a.RawFirst() == 0)
        return (float *)&ECBase::ECDynArray<Math::VectorUA4f>::s_default;
    if (!((unsigned int)(a.RawLast() - a.RawFirst()) > 0u))
        _invalid_parameter_noinfo();
    return (float *)a.RawFirst();
}

__forceinline float *ConstAt1(std::vector<Math::Float4> &v)
{
    ECBase::ECDynArray<Math::Float4> &a = static_cast<ECBase::ECDynArray<Math::Float4> &>(v);
    unsigned n = a.RawFirst() == 0 ? 0 : a.RawLast() - a.RawFirst();
    return n > 1 ? (float *)(a.RawFirst() + 1) : (float *)&ECBase::ECDynArray<Math::VectorUA4f>::s_default;
}

__forceinline Math::Float4 *Data(std::vector<Math::Float4> &v)
{
    ECBase::ECDynArray<Math::Float4> &a = static_cast<ECBase::ECDynArray<Math::Float4> &>(v);
    unsigned n = a.RawFirst() == 0 ? 0 : a.RawLast() - a.RawFirst();
    if (n)
    {
        Math::Float4 *ptr = a.RawFirst();
        if (ptr > a.RawLast())
            _invalid_parameter_noinfo();
        if (ptr >= a.RawLast())
            _invalid_parameter_noinfo();
        return ptr;
    }
    else
    {
        return 0;
    }
}

typedef std::map<unsigned int, Math::Float4> VectorDefaultTree;

extern const unsigned int DAT_00AF046C;

typedef Map<unsigned int, Multithreading::SynchSafePointer<int> > TextureMap;

// TextureParameterMap has the same tree, default key and default handle as this
// Map instantiation.

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

void __cdecl DestroyXMLParser(IXMLParser *parser);

} // namespace XMLParser2
// From src/Rendering/0x004F88C0_Graphics_ProvideFloatParameter.cpp
// FUNCTION: 0x004F88C0
bool __cdecl Graphics::ProvideFloatParameter(int usageId, void *renderContext, void *parameter, int arg4)
{
    float value;
    switch (usageId)
    {
    case 0x29:
        value = (float)g_graphics->applicationTime;
        break;
    case 0x2a:
        value = g_sceneFocalPlane;
        break;
    case 0x2b:
        value = g_graphics->frameSeconds;
        break;
    case 0xf:
        value = ((Renderer::RenderContext *)renderContext)->flipbookCoord;
        break;
    case 0x13: {
        Renderer::RenderContext *rc = (Renderer::RenderContext *)renderContext;
        Renderer::FBFloat32Resource *res = (Renderer::FBFloat32Resource *)rc->GetCurrentShaderParam();
        value = res->GetValue();
        break;
    }
    default:
        return false;
    }
    static_cast<Graphics::MaterialParam *>(parameter)->SetValue(&value, 4, (void *)arg4);
    return true;
}

// From src/Rendering/0x004F8970_Graphics_ProvideColorParameter.cpp
// FUNCTION: 0x004F8970
bool Graphics::ProvideColorParameter(int usageId, void *renderContext, void *parameter, int arg4)
{
    ColorValue v = {0.0f, 0.0f, 0.0f, 0.0f};
    switch (usageId)
    {
    case 0x10: {
        char *rc = (char *)renderContext;
        *(int *)&v.x = *(int *)(rc + 0xd0);
        *(int *)&v.y = *(int *)(rc + 0xd4);
        *(int *)&v.z = *(int *)(rc + 0xd8);
        *(int *)&v.w = *(int *)(rc + 0xdc);
        break;
    }
    case 0x13: {
        Renderer::RenderContext *rc = (Renderer::RenderContext *)renderContext;
        int *sp = (int *)rc->GetCurrentShaderParam();
        *(int *)&v.x = sp[0];
        *(int *)&v.y = sp[1];
        *(int *)&v.z = sp[2];
        *(int *)&v.w = sp[3];
        break;
    }
    default:
        return false;
    }
    static_cast<Graphics::MaterialParam *>(parameter)->SetValue(&v, 0x10, (void *)arg4);
    return true;
}

// From src/Rendering/0x004F8A10_Graphics_ProvideBufferParameter.cpp
// FUNCTION: 0x004F8A10
bool __cdecl Graphics::ProvideBufferParameter(int usage, bool flag, void *renderContext, void **outData,
                                              unsigned int *outSize)
{
    switch (usage)
    {
    case 0x12:
        *outData = (void *)static_cast<GraphicsStructures::ObjectNodeMesh *>(
                       static_cast<Renderer::RenderContext *>(renderContext)->drawnObject)
                       ->ptr1B0;
        *outSize = (unsigned int)static_cast<GraphicsStructures::ObjectNodeMesh *>(
                       static_cast<Renderer::RenderContext *>(renderContext)->drawnObject)
                       ->word1B4
                   << 4;
        return true;
    case 0x2c: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        ((Graphics::ISceneInstance *)g->GetCurrentScene())->GetSkyParameters(outData, outSize);
        return true;
    }
    case 0x2d: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        ((Graphics::ISceneInstance *)g->GetCurrentScene())->GetCloudParameters(outData, outSize);
        return true;
    }
    case 0x2e: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        ((Graphics::ISceneInstance *)g->GetCurrentScene())->GetFogParameters(outData, outSize);
        return true;
    }
    case 0x2f: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        ((Graphics::ISceneInstance *)g->GetCurrentScene())->GetWaterFogParameters(outData, (int *)outSize);
        return true;
    }
    case 0x11: {
        Graphics::IRenderableNode *e8 = static_cast<Renderer::RenderContext *>(renderContext)->currentNode;
        Renderer::LightState *pLVar2 = (Renderer::LightState *)e8->GetLightState();
        if (pLVar2 != 0)
        {
            pLVar2->ProvideLightParams(static_cast<Renderer::RenderContext *>(renderContext)->currentNode, outData,
                                       outSize, static_cast<Renderer::RenderContext *>(renderContext)->ambientColor);
            return true;
        }
        break;
    }
    case 0x1b: {
        Renderer::LightState *pLVar2 =
            (Renderer::LightState *)(static_cast<Renderer::RenderContext *>(renderContext)->currentNode)
                ->GetLightState();
        if (pLVar2 != 0)
        {
            pLVar2->ProvideLightProbeIrradiance(static_cast<Renderer::RenderContext *>(renderContext)->currentNode,
                                                outData, outSize,
                                                static_cast<Renderer::RenderContext *>(renderContext)->ambientColor);
            return true;
        }
        break;
    }
    case 0x1c:
        SpeedTree::GetInstanceWindMatrices(static_cast<Renderer::RenderContext *>(renderContext)->speedTreeInstance,
                                           outData, outSize);
        return true;
    case 0x1d:
        SpeedTree::GetInstanceLeafAngles(static_cast<GraphicsStructures::SpeedTreeInstance *>(
                                             static_cast<Renderer::RenderContext *>(renderContext)->speedTreeInstance),
                                         outData, outSize);
        return true;
    case 0x16: {
        void *pvVar3 = Renderer::ShadowMaps::GetCurrentPartition();
        if (pvVar3 != 0)
        {
            *outData = (char *)pvVar3 + 0x40;
            *outSize = 0x40;
            return true;
        }
        break;
    }
    case 0x19:
        *outData = &Renderer::ShadowMaps::s_shaderBuffer;
        *outSize = 0x90;
        return true;
    case 0x14: {
        void *pvVar3 = (void *)((Renderer::RenderContext *)renderContext)->GetCurrentShaderParam();
        *outData = pvVar3;
        return true;
    }
    case 0x15: {
        Renderer::LightState *pLVar2 =
            (Renderer::LightState *)(static_cast<Renderer::RenderContext *>(renderContext)->currentNode)
                ->GetLightState();
        Renderer::ShaderControlBooleans *sb =
            (Renderer::ShaderControlBooleans *)(static_cast<Renderer::RenderContext *>(renderContext)->currentNode)
                ->GetMaterialInstance();
        if (pLVar2 != 0)
        {
            pLVar2->SetShaderControlBooleans(sb, flag);
        }
        Graphics::IBaseObject *owner =
            (static_cast<Renderer::RenderContext *>(renderContext)->currentNode)->GetOwnerObject();
        GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(owner);
        sb->SetBoolean(4, flag, object->hasAppliedRemoteMaterial);
        sb->SetBoolean(5, flag, *reinterpret_cast<bool *>(&g_depthPassColorWrite));
        sb->GetData(outData, outSize);
        return true;
    }
    }
    return false;
}

// From src/Rendering/0x004F8CE0_Graphics_ProvideTextureParameter.cpp
// FUNCTION: 0x004F8CE0
bool __cdecl Graphics::ProvideTextureParameter(int usage, void *renderContext, void **outData, unsigned int *outSize)
{
    void *pvVar1;
    switch (usage)
    {
    case 0x1a: {
        Renderer::LightState *ls = ((Renderer::RenderContext *)renderContext)->currentNode->GetLightState();
        if (ls == 0)
            goto fail;
        ls->ProvideLightProbeCube(outData, outSize,
                                  static_cast<Renderer::RenderContext *>(renderContext)->ambientColor);
        return true;
    }
    case 0x17:
        pvVar1 = Renderer::ShadowMaps::GetNearPartition();
        if (pvVar1 == 0)
            goto fail;
        pvVar1 = &static_cast<Renderer::ShadowMaps::Partition *>(pvVar1)->shadowTarget->textureHandle;
        break;
    case 0x18:
        pvVar1 = Renderer::ShadowMaps::GetFarPartition();
        if (pvVar1 == 0)
            goto fail;
        pvVar1 = &static_cast<Renderer::ShadowMaps::Partition *>(pvVar1)->shadowTarget->textureHandle;
        break;
    case 0x14:
        pvVar1 = (void *)((Renderer::RenderContext *)renderContext)->GetCurrentShaderParam();
        break;
    case 0x31:
        pvVar1 = Renderer::GetPreallocatedResource(1);
        pvVar1 = &static_cast<Renderer::FBRenderTargetResource *>(pvVar1)->textureHandle;
        break;
    case 0x32:
        pvVar1 = Renderer::GetColorCurveTextureRef();
        break;
    default:
        goto fail;
    }
    *outData = pvVar1;
    *outSize = 8;
    return true;
fail:
    return false;
}

// The element, or s_default past the end: out of line in the exe for this
// element type, with Graphics' code.
// FUNCTION: 0x004F8DC0
template <> __declspec(noinline) void *ECBase::ECDynArray<Graphics::IAnimatableNode *>::At(unsigned int n)
{
    if (n < this->size())
        return &std::vector<Graphics::IAnimatableNode *>::operator[](n);
    return &s_default;
}

// Out of line in the exe for this element (0x004F8DC0), defined after
// ProvideVector4Parameter, its caller.
template <> void *ECBase::ECDynArray<Graphics::IAnimatableNode *>::At(unsigned int n);

// From src/Rendering/0x004F8DF0_Graphics_ProvideVector4Parameter.cpp
// FUNCTION: 0x004F8DF0
bool __cdecl Graphics::ProvideVector4Parameter(int usageId, void *renderContext, void *parameter, int arg4)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    Math::Vector4f *pfVar2;
    switch (usageId)
    {
    case 0x28:
        pfVar2 = (Math::Vector4f *)((Renderer::RenderContext *)renderContext)->GetCameraPosition();
        v = *pfVar2;
        break;
    case 0x13:
        pfVar2 = (Math::Vector4f *)((Renderer::RenderContext *)renderContext)->GetCurrentShaderParam();
        v = *pfVar2;
        break;
    case 0x30:
        v.x = (float)(unsigned)Renderer::FrameBufferEffects::s_mainWidth;
        v.y = (float)(unsigned)Renderer::FrameBufferEffects::s_mainHeight;
        v.z = Renderer::FrameBufferEffects::s_viewportScaleX;
        v.w = Renderer::FrameBufferEffects::s_viewportScaleY;
        break;
    case 0x1e: {
        GraphicsStructures::Object *h = static_cast<GraphicsStructures::ObjectNode *>(
                                            static_cast<Renderer::RenderContext *>(renderContext)->drawnObject)
                                            ->owner;
        int uVar3 = h ? h->headBaseNodeIndex : -1;
        _ReadWriteBarrier();
        bool valid = uVar3 >= 0;
        volatile int savedIndex = uVar3;
        if (valid)
        {
            Graphics::IAnimatableNode **piVar4 = (Graphics::IAnimatableNode **)h->boneNodes.At(uVar3);
            if (*piVar4 != 0)
            {
                (*piVar4)->GetWorldTranslation(&v.x);
            }
        }
        v.w = (float)(int &)savedIndex;
        break;
    }
    default:
        return false;
    }
    static_cast<Graphics::MaterialParam *>(parameter)->SetValue(&v, 0x10, (void *)arg4);
    return true;
}

// From src/Rendering/0x004F8F50_Graphics_ProvideRemoteMaterialParams.cpp
// FUNCTION: 0x004F8F50
bool __cdecl Graphics::ProvideRemoteMaterialParams(int usageId, void *renderContext, void *parameter, int arg4)
{
    static ECBase::ECDynArray<Math::Float4> s_constants(0u);
    if (usageId != 0x1f)
        return false;

    char *src = (char *)static_cast<GraphicsStructures::ObjectNode *>(
                    static_cast<Renderer::RenderContext *>(renderContext)->drawnObject)
                    ->owner->appliedRemoteMaterial;

    Math::VectorUA4f local_1c(1.0f, 1.0f, 1.0f, 1.0f);
    Math::VectorUA4f local_2c(1.0f, 1.0f, 1.0f, 1.0f);
    float f08 = 1.0f;
    float &f40 = *(float *)&renderContext;
    float &f3c = *(float *)&usageId;
    f40 = 0.0f;
    f08 = 1.0f;
    f3c = 0.0f;
    if (src != 0)
    {
        if (*(char **)(src + 0x38) != 0)
            local_2c.Math::VectorUA4f::VectorUA4f(*(char **)(src + 0x38) + 0x2d4);
        local_1c.Math::VectorUA4f::VectorUA4f(src);
        f40 = *(float *)(src + 0x34);
        f08 = *(float *)(src + 0x2c);
        if (*(src + 0x30) != 0)
            f3c = 1.0f;
        else
            f3c = 0.0f;
    }

    s_constants.resize(2);

    ConstAt0(s_constants)[0] = local_1c.x * local_2c.x;
    ConstAt0(s_constants)[1] = local_1c.y * local_2c.y;
    ConstAt0(s_constants)[2] = local_1c.z * local_2c.z;
    ConstAt0(s_constants)[3] = local_2c.w;
    ConstAt1(s_constants)[0] = f40;
    ConstAt1(s_constants)[1] = f08;
    ConstAt1(s_constants)[2] = f3c;
    ConstAt1(s_constants)[3] = 1.0f;

    Math::Float4 *ptr = Data(s_constants);
    static_cast<Graphics::MaterialParam *>(parameter)->SetValue(ptr, 0x20, (void *)arg4);
    return true;
}

// From src/Rendering/0x004F9250_Graphics_ProvideShaderParameter.cpp
// FUNCTION: 0x004F9250
bool __cdecl Graphics::ProvideShaderParameter(Graphics::MaterialParam *param, Renderer::RenderContext *renderContext,
                                              Graphics::MaterialParameterBlock *passBlock)
{
    void *outData;
    // The byte flag dies before the callee writes the output size.
    union {
        unsigned int size;
        bool flag;
    } resourceSize;
    Graphics::MaterialParam *parameter = param;
    int usage = parameter->usage;
    if (usage != 0)
    {
        int type = parameter->GetType();
        void *data = parameter->GetValueReference();
        renderContext->SetCurrentShaderParam(data);
        switch (type)
        {
        case 5:
            return Graphics::ProvideMatrixParameter(usage, (Math::Matrix4x4f *)renderContext, parameter,
                                                    (int)passBlock);
        case 1:
            return Graphics::ProvideFloatParameter(usage, (Math::Matrix4x4f *)renderContext, parameter, (int)passBlock);
        case 4:
            return Graphics::ProvideColorParameter(usage, (Math::Matrix4x4f *)renderContext, parameter, (int)passBlock);
        case 2:
            return Graphics::ProvideVector4Parameter(usage, (Math::Matrix4x4f *)renderContext, parameter,
                                                     (int)passBlock);
        case 7: {
            resourceSize.flag = reinterpret_cast<const bool &>(parameter->flag); // read as the bool it holds
            if (Graphics::ProvideBufferParameter(usage, resourceSize.flag, (Math::Matrix4x4f *)renderContext, &outData,
                                                 &resourceSize.size))
            {
                parameter->SetValue(outData, resourceSize.size, passBlock);
                return true;
            }
            return false;
        }
        case 0: {
            if (Graphics::ProvideTextureParameter(usage, (Math::Matrix4x4f *)renderContext, &outData,
                                                  &resourceSize.size))
            {
                parameter->SetValue(outData, resourceSize.size, passBlock);
                return true;
            }
            return false;
        }
        case 3:
            return Graphics::ProvideRemoteMaterialParams(usage, (Math::Matrix4x4f *)renderContext, parameter,
                                                         (int)passBlock);
        default:
            return false;
        }
    }
    return false;
}

// FUNCTION: 0x004F9390
Multithreading::SynchSafePointer<Graphics::Material> *Graphics::MaterialObject::GetMaterialHandle()
{
    return reinterpret_cast<Multithreading::SynchSafePointer<Material> *>(&handle);
}

// FUNCTION: 0x004F93A0
bool Graphics::MaterialState::IsValid()
{
    return valid;
}

// Out of line in the exe for this element (0x004F8DC0), defined after
// ProvideVector4Parameter, its caller.
template <> void *ECBase::ECDynArray<GraphicsStructures::ObjectNode *>::At(unsigned int n);

// Device state ids returned by Graphics::ParseDeviceStateName.
enum DeviceStateId
{
    DS_ZENABLE = 0,
    DS_FILLMODE = 1,
    DS_SHADEMODE = 2,
    DS_ZWRITEENABLE = 3,
    DS_ALPHATESTENABLE = 4,
    DS_SRCBLEND = 5,
    DS_DESTBLEND = 6,
    DS_CULLMODE = 7,
    DS_ZFUNC = 8,
    DS_ALPHAREF = 9,
    DS_ALPHAFUNC = 10,
    DS_ALPHABLENDENABLE = 11,
    DS_FOGENABLE = 12,
    DS_FOGCOLOR = 13,
    DS_FOGTABLEMODE = 14,
    DS_FOGSTART = 15,
    DS_FOGEND = 16,
    DS_FOGDENSITY = 17,
    DS_RANGEFOGENABLE = 18,
    DS_STENCILENABLE = 19,
    DS_STENCILFAIL = 20,
    DS_STENCILZFAIL = 21,
    DS_STENCILPASS = 22,
    DS_STENCILFUNC = 23,
    DS_STENCILREF = 24,
    DS_STENCILMASK = 25,
    DS_STENCILWRITEMASK = 26,
    DS_CLIPPING = 27,
    DS_FOGVERTEXMODE = 28,
    DS_CLIPPLANEENABLE = 29,
    DS_MULTISAMPLEANTIALIAS = 30,
    DS_MULTISAMPLEMASK = 31,
    DS_COLORWRITEMASK = 32,
    DS_BLENDOP = 33,
    DS_SCISSORTESTENABLE = 34,
    DS_SLOPESCALEDEPTHBIAS = 35,
    DS_TWOSIDEDSTENCILMODE = 36,
    DS_CCW_STENCILFAIL = 37,
    DS_CCW_STENCILZFAIL = 38,
    DS_CCW_STENCILPASS = 39,
    DS_CCW_STENCILFUNC = 40,
    DS_COLORWRITEMASK1 = 41,
    DS_COLORWRITEMASK2 = 42,
    DS_COLORWRITEMASK3 = 43,
    DS_BLENDFACTOR = 44,
    DS_SRGBWRITEENABLE = 45,
    DS_DEPTHBIAS = 46,
    DS_SEPARATEALPHABLENDENABLE = 47,
    DS_SRCBLENDALPHA = 48,
    DS_DESTBLENDALPHA = 49,
    DS_BLENDOPALPHA = 50,
};

// From src/Rendering/0x004F93B0_Graphics_ParseDeviceStateName.cpp
// FUNCTION: 0x004F93B0
int Graphics::MaterialState::ParseDeviceStateName(const ECBase::ECString &nameRef)
{
    ECBase::ECString *name = const_cast<ECBase::ECString *>(&nameRef);
    if (*name == L"DS_ZENABLE")
        return DS_ZENABLE;
    if (*name == L"DS_FILLMODE")
        return DS_FILLMODE;
    if (*name == L"DS_SHADEMODE")
        return DS_SHADEMODE;
    if (*name == L"DS_ZWRITEENABLE")
        return DS_ZWRITEENABLE;
    if (*name == L"DS_ALPHATESTENABLE")
        return DS_ALPHATESTENABLE;
    if (*name == L"DS_SRCBLEND")
        return DS_SRCBLEND;
    if (*name == L"DS_DESTBLEND")
        return DS_DESTBLEND;
    if (*name == L"DS_CULLMODE")
        return DS_CULLMODE;
    if (*name == L"DS_ZFUNC")
        return DS_ZFUNC;
    if (*name == L"DS_ALPHAREF")
        return DS_ALPHAREF;
    if (*name == L"DS_ALPHAFUNC")
        return DS_ALPHAFUNC;
    if (*name == L"DS_ALPHABLENDENABLE")
        return DS_ALPHABLENDENABLE;
    if (*name == L"DS_FOGENABLE")
        return DS_FOGENABLE;
    if (*name == L"DS_FOGCOLOR")
        return DS_FOGCOLOR;
    if (*name == L"DS_FOGTABLEMODE")
        return DS_FOGTABLEMODE;
    if (*name == L"DS_FOGSTART")
        return DS_FOGSTART;
    if (*name == L"DS_FOGEND")
        return DS_FOGEND;
    if (*name == L"DS_FOGDENSITY")
        return DS_FOGDENSITY;
    if (*name == L"DS_RANGEFOGENABLE")
        return DS_RANGEFOGENABLE;
    if (*name == L"DS_STENCILENABLE")
        return DS_STENCILENABLE;
    if (*name == L"DS_STENCILFAIL")
        return DS_STENCILFAIL;
    if (*name == L"DS_STENCILZFAIL")
        return DS_STENCILZFAIL;
    if (*name == L"DS_STENCILPASS")
        return DS_STENCILPASS;
    if (*name == L"DS_STENCILFUNC")
        return DS_STENCILFUNC;
    if (*name == L"DS_STENCILREF")
        return DS_STENCILREF;
    if (*name == L"DS_STENCILMASK")
        return DS_STENCILMASK;
    if (*name == L"DS_STENCILWRITEMASK")
        return DS_STENCILWRITEMASK;
    if (*name == L"DS_CLIPPING")
        return DS_CLIPPING;
    if (*name == L"DS_FOGVERTEXMODE")
        return DS_FOGVERTEXMODE;
    if (*name == L"DS_CLIPPLANEENABLE")
        return DS_CLIPPLANEENABLE;
    if (*name == L"DS_MULTISAMPLEANTIALIAS")
        return DS_MULTISAMPLEANTIALIAS;
    if (*name == L"DS_MULTISAMPLEMASK")
        return DS_MULTISAMPLEMASK;
    if (*name == L"DS_COLORWRITEMASK")
        return DS_COLORWRITEMASK;
    if (*name == L"DS_BLENDOP")
        return DS_BLENDOP;
    if (*name == L"DS_SCISSORTESTENABLE")
        return DS_SCISSORTESTENABLE;
    if (*name == L"DS_SLOPESCALEDEPTHBIAS")
        return DS_SLOPESCALEDEPTHBIAS;
    if (*name == L"DS_TWOSIDEDSTENCILMODE")
        return DS_TWOSIDEDSTENCILMODE;
    if (*name == L"DS_CCW_STENCILFAIL")
        return DS_CCW_STENCILFAIL;
    if (*name == L"DS_CCW_STENCILZFAIL")
        return DS_CCW_STENCILZFAIL;
    if (*name == L"DS_CCW_STENCILPASS")
        return DS_CCW_STENCILPASS;
    if (*name == L"DS_CCW_STENCILFUNC")
        return DS_CCW_STENCILFUNC;
    if (*name == L"DS_COLORWRITEMASK1")
        return DS_COLORWRITEMASK1;
    if (*name == L"DS_COLORWRITEMASK2")
        return DS_COLORWRITEMASK2;
    if (*name == L"DS_COLORWRITEMASK3")
        return DS_COLORWRITEMASK3;
    if (*name == L"DS_BLENDFACTOR")
        return DS_BLENDFACTOR;
    if (*name == L"DS_SRGBWRITEENABLE")
        return DS_SRGBWRITEENABLE;
    if (*name == L"DS_DEPTHBIAS")
        return DS_DEPTHBIAS;
    if (*name == L"DS_SEPARATEALPHABLENDENABLE")
        return DS_SEPARATEALPHABLENDENABLE;
    if (*name == L"DS_SRCBLENDALPHA")
        return DS_SRCBLENDALPHA;
    if (*name == L"DS_DESTBLENDALPHA")
        return DS_DESTBLENDALPHA;
    return (*name == L"DS_BLENDOPALPHA") ? DS_BLENDOPALPHA : -1;
}

// Device state value tokens returned by Graphics::ParseDeviceStateValue.
enum DeviceStateValueId
{
    ZBUFFERENABLE_FALSE = 0,
    ZBUFFERENABLE_TRUE = 1,
    ZBUFFER_USEW = 2,
    FILL_POINT = 3,
    FILL_WIREFRAME = 4,
    FILL_SOLID = 5,
    SHADE_FLAT = 6,
    SHADE_GOURAUD = 7,
    BLEND_ZERO = 8,
    BLEND_ONE = 9,
    BLEND_SRCCOLOR = 10,
    BLEND_INVSRCCOLOR = 11,
    BLEND_SRCALPHA = 12,
    BLEND_INVSRCALPHA = 13,
    BLEND_DESTALPHA = 14,
    BLEND_INVDESTALPHA = 15,
    BLEND_DESTCOLOR = 16,
    BLEND_INVDESTCOLOR = 17,
    BLEND_SRCALPHASAT = 18,
    BLEND_BLENDFACTOR = 21,
    BLEND_INVBLENDFACTOR = 22,
    CULL_NONE = 23,
    CULL_CW = 24,
    CULL_CCW = 25,
    CMP_NEVER = 26,
    CMP_LESS = 27,
    CMP_EQUAL = 28,
    CMP_LESSEQUAL = 29,
    CMP_GREATER = 30,
    CMP_NOTEQUAL = 31,
    CMP_GREATEREQUAL = 32,
    CMP_ALWAYS = 33,
    FOG_NONE = 34,
    FOG_EXP = 35,
    FOG_EXP2 = 36,
    FOG_LINEAR = 37,
    STENCILOP_KEEP = 38,
    STENCILOP_ZERO = 39,
    STENCILOP_REPLACE = 40,
    STENCILOP_INCRSAT = 41,
    STENCILOP_DECRSAT = 42,
    STENCILOP_INVERT = 43,
    STENCILOP_INCR = 44,
    STENCILOP_DECR = 45,
    BLENDOP_ADD = 46,
    BLENDOP_SUBTRACT = 47,
    BLENDOP_REVSUBTRACT = 48,
    BLENDOP_MIN = 49,
    BLENDOP_MAX = 50,
};

// Sampler state ids returned by Graphics::ParseSamplerStateName.
enum SamplerStateId
{
    SAMP_ADDRESSU = 0,
    SAMP_ADDRESSV = 1,
    SAMP_ADDRESSW = 2,
    SAMP_MAGFILTER = 3,
    SAMP_MINFILTER = 4,
    SAMP_MIPFILTER = 5,
    SAMP_MIPMAPLODBIAS = 6,
    SAMP_MAXMIPLEVEL = 7,
    SAMP_SRGBTEXTURE = 9,
    SAMP_ELEMENTINDEX = 10,
    SAMP_BORDERCOLOR = 11,
};

// Sampler state value tokens returned by Graphics::ParseSamplerStateValue.
enum SamplerStateValueId
{
    TEXADD_WRAP = 0,
    TEXADD_MIRROR = 1,
    TEXADD_CLAMP = 2,
    TEXADD_BORDER = 3,
    TEXADD_MIRRORONCE = 4,
    TEXFILT_NONE = 5,
    TEXFILT_POINT = 6,
    TEXFILT_LINEAR = 7,
    TEXFILT_ANISOTROPIC = 8,
    TEXFILT_PYRAMIDALQUAD = 9,
    TEXFILT_GAUSSIANQUAD = 10,
};

// From src/Rendering/0x004F98B0_Graphics_ParseDeviceStateValue.cpp
// FUNCTION: 0x004F98B0
unsigned int Graphics::MaterialState::ParseDeviceStateValue(const ECBase::ECString &value)
{
    ECBase::ECString *s = const_cast<ECBase::ECString *>(&value);
    if (*s == L"ZBUFFERENABLE_FALSE")
        return ZBUFFERENABLE_FALSE;
    if (*s == L"ZBUFFERENABLE_TRUE")
        return ZBUFFERENABLE_TRUE;
    if (*s == L"ZBUFFER_USEW")
        return ZBUFFER_USEW;
    if (*s == L"FILL_POINT")
        return FILL_POINT;
    if (*s == L"FILL_WIREFRAME")
        return FILL_WIREFRAME;
    if (*s == L"FILL_SOLID")
        return FILL_SOLID;
    if (*s == L"SHADE_FLAT")
        return SHADE_FLAT;
    if (*s == L"SHADE_GOURAUD")
        return SHADE_GOURAUD;
    if (*s == L"BLEND_ZERO")
        return BLEND_ZERO;
    if (*s == L"BLEND_ONE")
        return BLEND_ONE;
    if (*s == L"BLEND_SRCCOLOR")
        return BLEND_SRCCOLOR;
    if (*s == L"BLEND_INVSRCCOLOR")
        return BLEND_INVSRCCOLOR;
    if (*s == L"BLEND_SRCALPHA")
        return BLEND_SRCALPHA;
    if (*s == L"BLEND_INVSRCALPHA")
        return BLEND_INVSRCALPHA;
    if (*s == L"BLEND_DESTALPHA")
        return BLEND_DESTALPHA;
    if (*s == L"BLEND_INVDESTALPHA")
        return BLEND_INVDESTALPHA;
    if (*s == L"BLEND_DESTCOLOR")
        return BLEND_DESTCOLOR;
    if (*s == L"BLEND_INVDESTCOLOR")
        return BLEND_INVDESTCOLOR;
    if (*s == L"BLEND_SRCALPHASAT")
        return BLEND_SRCALPHASAT;
    if (*s == L"BLEND_BLENDFACTOR")
        return BLEND_BLENDFACTOR;
    if (*s == L"BLEND_INVBLENDFACTOR")
        return BLEND_INVBLENDFACTOR;
    if (*s == L"CULL_NONE")
        return CULL_NONE;
    if (*s == L"CULL_CW")
        return CULL_CW;
    if (*s == L"CULL_CCW")
        return CULL_CCW;
    if (*s == L"CMP_NEVER")
        return CMP_NEVER;
    if (*s == L"CMP_LESS")
        return CMP_LESS;
    if (*s == L"CMP_EQUAL")
        return CMP_EQUAL;
    if (*s == L"CMP_LESSEQUAL")
        return CMP_LESSEQUAL;
    if (*s == L"CMP_GREATER")
        return CMP_GREATER;
    if (*s == L"CMP_NOTEQUAL")
        return CMP_NOTEQUAL;
    if (*s == L"CMP_GREATEREQUAL")
        return CMP_GREATEREQUAL;
    if (*s == L"CMP_ALWAYS")
        return CMP_ALWAYS;
    if (*s == L"FOG_NONE")
        return FOG_NONE;
    if (*s == L"FOG_EXP")
        return FOG_EXP;
    if (*s == L"FOG_EXP2")
        return FOG_EXP2;
    if (*s == L"FOG_LINEAR")
        return FOG_LINEAR;
    if (*s == L"STENCILOP_KEEP")
        return STENCILOP_KEEP;
    if (*s == L"STENCILOP_ZERO")
        return STENCILOP_ZERO;
    if (*s == L"STENCILOP_REPLACE")
        return STENCILOP_REPLACE;
    if (*s == L"STENCILOP_INCRSAT")
        return STENCILOP_INCRSAT;
    if (*s == L"STENCILOP_DECRSAT")
        return STENCILOP_DECRSAT;
    if (*s == L"STENCILOP_INVERT")
        return STENCILOP_INVERT;
    if (*s == L"STENCILOP_INCR")
        return STENCILOP_INCR;
    if (*s == L"STENCILOP_DECR")
        return STENCILOP_DECR;
    if (*s == L"BLENDOP_ADD")
        return BLENDOP_ADD;
    if (*s == L"BLENDOP_SUBTRACT")
        return BLENDOP_SUBTRACT;
    if (*s == L"BLENDOP_REVSUBTRACT")
        return BLENDOP_REVSUBTRACT;
    if (*s == L"BLENDOP_MIN")
        return BLENDOP_MIN;
    if (*s == L"BLENDOP_MAX")
        return BLENDOP_MAX;
    if (*s == L"TRUE")
        return 1;
    if (*s == L"FALSE")
        return 0;
    int result = const_cast<ECBase::ECString *>(s)->WideToLong();
    if (result == 0)
    {
        float f = const_cast<ECBase::ECString *>(s)->WideToFloat();
        if (f != 0.0f)
            return *(unsigned int *)&f;
    }
    return result;
}

// From src/Rendering/0x004F9DE0_Graphics_ParseSamplerStateName.cpp
// FUNCTION: 0x004F9DE0
int Graphics::MaterialState::ParseSamplerStateName(const ECBase::ECString &nameRef)
{
    ECBase::ECString *name = const_cast<ECBase::ECString *>(&nameRef);
    bool bVar1;

    bVar1 = name->operator==((const wchar_t *)L"SAMP_ADDRESSU");
    if (bVar1)
    {
        return SAMP_ADDRESSU;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_ADDRESSV");
    if (bVar1)
    {
        return SAMP_ADDRESSV;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_ADDRESSW");
    if (bVar1)
    {
        return SAMP_ADDRESSW;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MAGFILTER");
    if (bVar1)
    {
        return SAMP_MAGFILTER;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MINFILTER");
    if (bVar1)
    {
        return SAMP_MINFILTER;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MIPFILTER");
    if (bVar1)
    {
        return SAMP_MIPFILTER;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MIPMAPLODBIAS");
    if (bVar1)
    {
        return SAMP_MIPMAPLODBIAS;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MAXMIPLEVEL");
    if (bVar1)
    {
        return SAMP_MAXMIPLEVEL;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MAXANISOTROPY");
    if (!bVar1)
    {
        bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_SRGBTEXTURE");
        if (bVar1)
        {
            return SAMP_SRGBTEXTURE;
        }
        bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_ELEMENTINDEX");
        if (bVar1)
        {
            return SAMP_ELEMENTINDEX;
        }
        bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_BORDERCOLOR");
        if (bVar1)
        {
            return SAMP_BORDERCOLOR;
        }
    }
    return -1;
}

// From src/Rendering/0x004F9F10_Graphics_ParseSamplerStateValue.cpp
// FUNCTION: 0x004F9F10
unsigned int Graphics::MaterialState::ParseSamplerStateValue(const ECBase::ECString &value)
{
    ECBase::ECString *s = const_cast<ECBase::ECString *>(&value);
    if (s->operator==((const wchar_t *)L"TEXADD_WRAP"))
        return TEXADD_WRAP;
    if (s->operator==((const wchar_t *)L"TEXADD_MIRROR"))
        return TEXADD_MIRROR;
    if (s->operator==((const wchar_t *)L"TEXADD_CLAMP"))
        return TEXADD_CLAMP;
    if (s->operator==((const wchar_t *)L"TEXADD_BORDER"))
        return TEXADD_BORDER;
    if (s->operator==((const wchar_t *)L"TEXADD_MIRRORONCE"))
        return TEXADD_MIRRORONCE;
    if (s->operator==((const wchar_t *)L"TEXFILT_NONE"))
        return TEXFILT_NONE;
    if (s->operator==((const wchar_t *)L"TEXFILT_POINT"))
        return TEXFILT_POINT;
    if (s->operator==((const wchar_t *)L"TEXFILT_LINEAR"))
        return TEXFILT_LINEAR;
    if (s->operator==((const wchar_t *)L"TEXFILT_ANISOTROPIC"))
        return TEXFILT_ANISOTROPIC;
    if (s->operator==((const wchar_t *)L"TEXFILT_PYRAMIDALQUAD"))
        return TEXFILT_PYRAMIDALQUAD;
    if (s->operator==((const wchar_t *)L"TEXFILT_GAUSSIANQUAD"))
        return TEXFILT_GAUSSIANQUAD;
    int result = s->WideToLong();
    if (result == 0)
    {
        float f = s->WideToFloat();
        if (f != 0.0f)
            return *(unsigned int *)&f;
    }
    return (unsigned int)result;
}

// FUNCTION: 0x004FA060 std::vector<Graphics::MaterialStateEntry>::size
template std::vector<Graphics::MaterialStateEntry>::size_type std::vector<Graphics::MaterialStateEntry>::size() const;

// From src/Rendering/0x004FA100_Graphics_MaterialState_GetMemoryFootprint.cpp
// FUNCTION: 0x004FA100
void Graphics::MaterialState::GetMemoryFootprint(int *main, int *other)
{
    *main = 0;
    *other = 0;
    *main += GetListByteSize() + 0x9c;
    *main = *main + name.size() * 2;
    int dc = deviceStates.InlineSize();
    int sc = samplerStates.InlineSize();
    *main = *main + dc * 8 + sc * 0x44;
}

// From
// src/Core/0x004FA1E0_Multithreading_SynchSafePointerListBase_SynchSafePointerListBase.cpp
// FUNCTION: 0x004FA1E0
Multithreading::SynchSafePointerListBase::~SynchSafePointerListBase()
{
}

// From
// src/Core/0x004FA240_Multithreading_SynchSafePointerListBase_IsUnreferenced.cpp
// FUNCTION: 0x004FA240
bool Multithreading::SynchSafePointerListBase::IsUnreferenced() const
{
    if (strongCount == 0)
        return true;
    return false;
}

// FUNCTION: 0x004FA270
Graphics::DeviceStatePair *Graphics::MaterialState::FindDeviceState(int state)
{
    unsigned count = deviceStates.InlineSize();
    DeviceStatePair *base = deviceStates.Begin();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (base[i].first == state)
        {
            return base + i;
        }
    }
    return 0;
}

static __forceinline Graphics::MaterialStateMap &AssignSamplerIndices(Graphics::MaterialStateMap &dest,
                                                                      const Graphics::MaterialStateMap &source)
{
    if (&dest != &source)
    {
        dest.values = source.values;
        dest.defaultKey = source.defaultKey;
        dest.defaultValue = source.defaultValue;
    }
    return dest;
}

// FUNCTION: 0x004FA350
Graphics::MaterialStateEntry &Graphics::MaterialStateEntry::operator=(const MaterialStateEntry &other)
{
    samplerStage = other.samplerStage;
    samplerState = other.samplerState;
    samplerStateValue = other.samplerStateValue;
    useSamplerName = other.useSamplerName;
    samplerIndex = other.samplerIndex;
    AssignSamplerIndices(samplerIndicesByShader, other.samplerIndicesByShader);
    samplerName = other.samplerName;
    return *this;
}

// From
// src/Core/0x004FA3D0_Multithreading_SynchSafePointerListBase_SynchSafePointerListBase.cpp
// FUNCTION: 0x004FA3D0
Multithreading::SynchSafePointerListBase::SynchSafePointerListBase() : holders(0), mutex(true, 0)
{
}

// FUNCTION: 0x004FA430
void Graphics::MaterialState::AddDeviceState(const ECBase::ECString &name, const ECBase::ECString &value)
{
    int state = ParseDeviceStateName(name);
    DeviceStatePair p;
    p.first = state;
    p.second = ParseDeviceStateValue(value);
    if (state != -1 && p.second != -1)
    {
        deviceStates.push_back(p);
    }
}

// From src/Rendering/0x004FA480_Graphics_MaterialState_AddDeviceStatePair.cpp
// FUNCTION: 0x004FA480
void Graphics::MaterialState::AddDeviceStatePair(void *pair)
{
    deviceStates.push_back(*static_cast<const DeviceStatePair *>(pair));
}

// FUNCTION: 0x004FA490
void Graphics::MaterialState::CreateDeviceStates(void *material)
{
    driver = GetCurrentDriver();
    Multithreading::SynchSafePointer<MaterialVertexShader> &shaderRef =
        *static_cast<Multithreading::SynchSafePointer<MaterialVertexShader> *>(material);
    VertexParams *deviceShader = shaderRef.Get()->GetDeviceShader();
    unsigned int count = samplerStates.InlineSize();
    unsigned int i = count;
    unsigned int mask = 0;
    for (; i != 0;)
    {
        --i;
        MaterialSamplerState &entry = samplerStates[i];
        if (entry.useSamplerName == 1)
        {
            int serial = shaderRef.Get()->GetSerial();
            if (entry.samplerIndicesByShader.values.find(serial) == entry.samplerIndicesByShader.values.end())
            {
                int &index = entry.samplerIndicesByShader.values[serial];
                index = static_cast<GraphicsDriver *>(driver)->vfunction69(deviceShader, entry.samplerName);
            }
            entry.samplerIndex = entry.samplerIndicesByShader.values[serial];
            if (static_cast<unsigned short>(entry.samplerIndex) != 0xffff)
                mask |= 1u << static_cast<unsigned short>(entry.samplerIndex);
        }
        else
        {
            mask |= 1u << entry.samplerStage;
        }
    }
    word50 = static_cast<unsigned short>(mask);
}

// FUNCTION: 0x004FA650 Graphics::MaterialStateEntry::MaterialStateEntry
// FUNCTION: 0x004FA860 Graphics::MaterialStateEntry::~MaterialStateEntry
void dao_emit_MaterialStateEntry_specials(Graphics::MaterialStateEntry *dst, const Graphics::MaterialStateEntry *src)
{
    new (dst) Graphics::MaterialStateEntry(*src);
    dst->~MaterialStateEntry();
}

// From src/Rendering/0x004FA8C0_Graphics_MaterialState_SetMaterialObject.cpp
// FUNCTION: 0x004FA8C0
bool Graphics::MaterialState::SetMaterialObject(void *safePointer)
{
    typedef Multithreading::SynchSafePointer<MaterialVertexShader> ShaderPointer;
    ShaderPointer *candidate = static_cast<ShaderPointer *>(safePointer);
    driver = GetCurrentDriver();
    if (driver == 0 || !candidate->IsValid())
    {
        return false;
    }
    // The shader serial getter folds with G2DA::GetColumnCount at offset 0x2C.
    if (!shader.IsValid() || reinterpret_cast<G2DA *>(shader.Get())->G2DA::GetColumnCount() !=
                                 reinterpret_cast<G2DA *>(candidate->Get())->G2DA::GetColumnCount())
    {
        shader = *candidate;
        shader.MakeWeak();
        CreateDeviceStates(safePointer);
    }
    static MaterialStateManager *s_stateManager = MaterialStateManager::Get();
    s_stateManager->SetState(&self);
    return true;
}

// FUNCTION: 0x004FB520
template <>
inline __declspec(noinline) ECBase::ECDynArray<Graphics::MaterialSamplerState>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        this->resize(count);
    }
}

ECBase::ECString *Graphics::MaterialState::GetName()
{
    return &name;
}

__forceinline wchar_t ResourceNameCharAt(const ECBase::ECString &name, unsigned i)
{
    if (i <= name.GetLength())
        return name.textref()[i];
    return 0;
}

// From src/Rendering/0x004FB6B0_Graphics_MaterialState_MaterialState.cpp
// FUNCTION: 0x004FB6B0
Graphics::MaterialState::MaterialState(void *device)
{
    shader = 0;
    driver = device;
    valid = true;
    serial = s_nextId;
    s_nextId++;
    self = this;
    word50 = 0;
}

// From src/Rendering/0x004FB7E0_Graphics_MaterialState_MaterialState.cpp
// FUNCTION: 0x004FB7E0
Graphics::MaterialState::~MaterialState()
{
    deviceStates.Clear(false);
    samplerStates.Clear(false);
}

// FUNCTION: 0x004FB8B0
void Graphics::MaterialState::AddSamplerState(int stage, const ECBase::ECString &name, const ECBase::ECString &value,
                                              const ECBase::ECString &texture)
{
    MaterialSamplerState entry;
    if (texture.empty())
    {
        entry.useSamplerName = false;
        entry.samplerStage = stage;
    }
    else
    {
        entry.useSamplerName = true;
        entry.samplerName.assign(texture.ToNarrow(), 0, ECBase::PoolCharString::npos);
        entry.samplerIndex = 0;
        entry.samplerStage = 0;
    }
    entry.samplerState = ParseSamplerStateName(name);
    entry.samplerStateValue = ParseSamplerStateValue(value);
    if (entry.samplerState != -1 && entry.samplerStage != -1)
        samplerStates.push_back(entry);
}

// FUNCTION: 0x004FBA20
void Graphics::MaterialState::Clone(void *into)
{
    Multithreading::SynchSafePointer<MaterialState> &copy =
        *static_cast<Multithreading::SynchSafePointer<MaterialState> *>(into);
    GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    copy = new MaterialState(driver);
    copy.Get()->SetName(name);
    copy.Get()->deviceStates = deviceStates;
    copy.Get()->samplerStates = samplerStates;
    copy.Get()->self.MakeWeak();
}

unsigned int Graphics::MaterialState::s_nextId;

// folded in the exe with Graphics::MaterialBuilderTemp::SetName (0x0050C500)
void Graphics::MaterialState::SetName(const ECBase::ECString &value)
{
    name = value;
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
void Graphics::MaterialState::Finalize()
{
}
