// The original translation unit of the object 0x004F85D0..0x004F93A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "dao_vc8_intrin.h"
#include <intrin.h>
#include "Graphics/MaterialStateEntry.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include <vector>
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

}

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

}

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

extern bool g_forceSimplePixelShader;

extern bool g_materialGlobalFlag;

namespace Multithreading
{
unsigned int GetCurrentThreadId();

}

extern unsigned int g_graphicsThreadId;

extern bool g_multiProcessorMode;

extern __m128 g_fogOverrideColor;

extern float g_fogOverrideIntensity;

extern float g_fogOverrideCap;

extern float g_fogOverrideZenith;

__forceinline wchar_t ResourceNameCharAt(const ECBase::ECString &name, unsigned i)
{
    if (i <= name.GetLength())
        return name.textref()[i];
    return 0;
}

struct __declspec(align(16)) MatrixStorage
{
    Math::Float4 row0, row1, row2, row3;
};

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
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Resources.h"
#include "Graphics/MaterialManager.h"

typedef std::map<unsigned int, Math::Float4> VectorDefaultTree;

template __declspec(noinline) void std::vector<Math::Float4>::resize(size_type newSize);

extern const unsigned int DAT_00AF046C;

typedef Map<unsigned int, Multithreading::SynchSafePointer<int> > TextureMap;

// TextureParameterMap has the same tree, default key and default handle as this
// Map instantiation.

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

void __cdecl DestroyXMLParser(IXMLParser *parser);

} // namespace XMLParser2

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

// From src/Rendering/0x00500DF0_Graphics_MaterialObject_AddTextureRequest.cpp
extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECString g_defaultMissingTextureName;

void dao_emit_Map_VectorUA4f_ctor(Map<unsigned int, Math::VectorUA4f> *p, Math::VectorUA4f v);

typedef Map<unsigned int, ECBase::ECDynArray<Math::Float4> > VectorArrayDefaults;

template <> __declspec(noalias) TextureMap::Iterator TextureMap::Find(const unsigned int &);

// Find's body is visible here, as the original unit's template gave it (one
// folded out-of-line body for 4-byte keys and values, 0x004FF140): the caller
// keeps the found node in a register across the call only so.
template <class K, class V> typename Map<K, V>::Iterator Map<K, V>::Find(const K &key)
{
    Iterator result;
    typename Tree::iterator found(entries.find(key));
    const typename Tree::iterator end(entries.end());
    if (found != end)
    {
        result.valid = true;
        result.it = found;
    }
    return result;
}
