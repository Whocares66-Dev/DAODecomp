// The legacy effects header carries private dependency stand-ins that conflict
// with the consolidated Graphics class and the standard library.
#include "Graphics/MaterialStateEntry.h"
#include <intrin.h>
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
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

#define Core FrameBufferCore
#include "Renderer/FrameBufferEffects.h"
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
}
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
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
}

namespace SpeedTree
{
void __cdecl GetInstanceWindMatrices(void *instance, void **outData, unsigned int *outSize);
}

#include "GraphicsStructures/Object.h"

extern unsigned char g_depthPassColorWrite;

namespace Renderer
{
namespace ShadowMaps
{
void *__cdecl GetNearPartition();
}
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
void *__cdecl GetFarPartition();
}
} // namespace Renderer

namespace Renderer
{
void *__cdecl GetPreallocatedResource(int index);
}

namespace Renderer
{
void *__cdecl GetColorCurveTextureRef();
}

#include "ECBase/ECDynArray.h"

namespace std
{
template __declspec(noinline) void vector<Math::Float4>::resize(size_type count);
} // namespace std

struct VectorStorage
{
    int pad;
    Math::Float4 *first, *last, *end;
};

__forceinline float *ConstAt0(std::vector<Math::Float4> &v)
{
    if (((VectorStorage *)&v)->first == 0 || ((VectorStorage *)&v)->last - ((VectorStorage *)&v)->first == 0)
        return (float *)&ECBase::ECDynArray<Math::VectorUA4f>::s_default;
    if (!((unsigned int)(((VectorStorage *)&v)->last - ((VectorStorage *)&v)->first) > 0u))
        _invalid_parameter_noinfo();
    return (float *)((VectorStorage *)&v)->first;
}

__forceinline float *ConstAt1(std::vector<Math::Float4> &v)
{
    unsigned n = ((VectorStorage *)&v)->first == 0 ? 0 : ((VectorStorage *)&v)->last - ((VectorStorage *)&v)->first;
    return n > 1 ? (float *)(((VectorStorage *)&v)->first + 1)
                 : (float *)&ECBase::ECDynArray<Math::VectorUA4f>::s_default;
}

__forceinline Math::Float4 *Data(std::vector<Math::Float4> &v)
{
    unsigned n = ((VectorStorage *)&v)->first == 0 ? 0 : ((VectorStorage *)&v)->last - ((VectorStorage *)&v)->first;
    if (n)
    {
        Math::Float4 *ptr = ((VectorStorage *)&v)->first;
        if (ptr > ((VectorStorage *)&v)->last)
            _invalid_parameter_noinfo();
        if (ptr >= ((VectorStorage *)&v)->last)
            _invalid_parameter_noinfo();
        return ptr;
    }
    else
    {
        return 0;
    }
}

bool g_forceSimplePixelShader;

bool g_materialGlobalFlag;

namespace Multithreading
{
unsigned int GetCurrentThreadId();
}

extern unsigned int g_graphicsThreadId;

bool g_multiProcessorMode;

__m128 g_fogOverrideColor;

float g_fogOverrideIntensity;

float g_fogOverrideCap;

float g_fogOverrideZenith;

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

// From src/Rendering/0x00503120_Graphics_SetMaterialGlobalFlag.cpp
// FUNCTION: 0x00503120
void Graphics::SetMaterialGlobalFlag(bool value)
{
    g_materialGlobalFlag = value;
}

// From src/Rendering/0x00503130_Graphics_GetMaterialGlobalFlag.cpp
// FUNCTION: 0x00503130
bool Graphics::GetMaterialGlobalFlag()
{
    return g_materialGlobalFlag;
}

// From src/Rendering/0x005278B0_Graphics_GetDirectDriver.cpp
// FUNCTION: 0x005278B0
Graphics::GraphicsDriver *Graphics::GetDirectDriver(void)
{
    return g_graphics->directDriver;
}

// From src/Rendering/0x005278C0_Graphics_GetCurrentDriver.cpp
// FUNCTION: 0x005278C0
Graphics::GraphicsDriver *__cdecl Graphics::GetCurrentDriver()
{
    unsigned int tid = Multithreading::GetCurrentThreadId();
    if (tid == g_graphicsThreadId)
        return g_graphics->renderThreadDriver;
    return g_graphics->directDriver;
}

// From src/Rendering/0x005278F0_Graphics_GetSubmitDriver.cpp
// FUNCTION: 0x005278F0
Graphics::GraphicsDriver *Graphics::GetSubmitDriver()
{
    return g_graphics->submitDriver;
}

// From src/Rendering/0x00527900_Graphics_SetMultiProcessorMode.cpp
// FUNCTION: 0x00527900
void Graphics::SetMultiProcessorMode(bool multiProcessor)
{
    bool m = multiProcessor;
    Eclipse::IGraphicsInternal *g = g_graphics;
    g_multiProcessorMode = m;
    if (m)
    {
        g->submitDriver = g->threadedDriver;
        return;
    }
    g->submitDriver = g->directDriver;
}

// From src/Rendering/0x00527930_Graphics_SelectRenderThreadDriver.cpp
// FUNCTION: 0x00527930
void __cdecl Graphics::SelectRenderThreadDriver(bool threaded)
{
    Eclipse::IGraphicsInternal *g = g_graphics;
    if (threaded && g_multiProcessorMode)
    {
        g->renderThreadDriver = g->threadedDriver;
        return;
    }
    g->renderThreadDriver = g->directDriver;
}

namespace Graphics
{
class IRenderable;
bool __cdecl CompareRenderablesByZDescending(IRenderable *a, IRenderable *b);
} // namespace Graphics

// From src/Rendering/0x005382E0_Graphics_CompareRenderablesByZDescending.cpp
// FUNCTION: 0x005382E0
bool __cdecl Graphics::CompareRenderablesByZDescending(IRenderable *a, IRenderable *b)
{
    Graphics::Vec3 pa;
    Graphics::Vec3 pb;
    Graphics::Vec3 *ra = ((Graphics::Renderable *)a)->GetPosition(&pa);
    Graphics::Vec3 *rb = ((Graphics::Renderable *)b)->GetPosition(&pb);
    if (ra->z > rb->z)
        return true;
    return false;
}

// From src/Rendering/0x005389B0_Graphics_SetFogOverride.cpp
// FUNCTION: 0x005389B0
void Graphics::SetFogOverride(const void *fog_or_null)
{
    if (fog_or_null == 0)
    {
        g_fogOverrideEnabled = false;
        return;
    }
    g_fogOverrideEnabled = true;
    g_fogOverrideColor = *(const __m128 *)fog_or_null;
    g_fogOverrideIntensity = ((const float *)fog_or_null)[4];
    g_fogOverrideCap = ((const float *)fog_or_null)[5];
    g_fogOverrideZenith = ((const float *)fog_or_null)[6];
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
