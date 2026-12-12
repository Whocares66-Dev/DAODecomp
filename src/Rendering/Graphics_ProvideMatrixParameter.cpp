// The original translation unit of the object 0x004F85D0..0x004F93A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include <vector>
#include "Math/Matrix4x4f.h"
#include "Math/Float4.h"
#include "Renderer/RenderContext.h"
#include "Graphics/MaterialObjectInstance.h"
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
#include "Renderer/ShadowMaps/ShaderBuffer.h"
#include "Renderer/FrameBufferEffects.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/RemoteMaterial.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/Texture.h"
#include "Math/VectorUA4f.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/Material.h"
#include "Renderer/EclipseUmbraCommander.h"
#include "Renderer/ShadowMaps.h"
#include "SpeedTree.h"

extern float g_sceneFocalPlane;

namespace SpeedTree
{

void __cdecl GetInstanceWindMatrices(GraphicsStructures::SpeedTreeInstance *instance, void **outData, unsigned int *outSize);

} // namespace SpeedTree

namespace Renderer
{
void *__cdecl GetColorCurveTextureRef();

} // namespace Renderer

extern template void std::vector<Math::VectorUA4f>::resize(size_type); // 0x0046C420

// FUNCTION: 0x004F85D0
bool __cdecl Graphics::ProvideMatrixParameter(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *arg4)
{
    bool bl = false;
    Math::Matrix4x4f local350;
    Math::Matrix4x4f local290;
    Math::Matrix4x4f temps[9];
    Math::Matrix4x4f local2d0;
    Math::Matrix4x4f local310;

    switch (usageId)
    {
    case 0x22:
        bl = true;
    case 0x21:
        local350 = renderContext->projection;
        break;
    case 0x24:
        bl = true;
    case 0x23:
        local350 = *renderContext->GetViewMatrix();
        break;
    case 0x26:
        bl = true;
    case 0x25:
        local350 = *renderContext->GetViewMatrix();
        local350 = *local350.InverseRigid(&temps[3]);
        break;
    case 2:
        bl = true;
    case 1:
        local350 = renderContext->objectMatrix;
        break;
    case 4:
        bl = true;
    case 3:
        local350 = renderContext->partMatrix;
        break;
    case 6:
        bl = true;
    case 5:
        local350 = *renderContext->partMatrix.InverseRigid(&temps[8]);
        break;
    case 8:
        bl = true;
    case 7:
        local350 = *Math::Matrix4x4f::Multiply(
            &temps[0],
            Math::Matrix4x4f::Multiply(&temps[5], &renderContext->projection,
                                       renderContext->GetViewMatrix()),
            &renderContext->partMatrix);
        break;
    case 10:
        bl = true;
    case 9:
        local350 = *Math::Matrix4x4f::Multiply(
            &temps[7], renderContext->GetViewMatrix(),
            &renderContext->partMatrix);
        break;
    case 12:
        bl = true;
    case 11:
        local350 = *Math::Matrix4x4f::Multiply(
                        &temps[2], renderContext->GetViewMatrix(),
                        &renderContext->partMatrix)
                        ->InverseRigid(&temps[1]);
        break;
    case 0x27:
        local350 = *Math::Matrix4x4f::Multiply(
            &temps[4], &renderContext->projection,
            renderContext->GetViewMatrix());
        break;
    case 14:
        bl = true;
    case 13:
        local2d0 = *Math::Matrix4x4f::Multiply(
            &temps[6], renderContext->GetViewMatrix(),
            &renderContext->partMatrix);
        local310 = *Math::Matrix4x4f::GetIdentity();
        local310.row0.w = local2d0.row0.w;
        local310.row1.w = local2d0.row1.w;
        local310.row2.w = local2d0.row2.w;
        local350 = *Math::Matrix4x4f::Multiply(&local290, &renderContext->projection, &local310);
        break;
    case 0x13:
        local350 = *static_cast<Math::Matrix4x4f *>(renderContext->GetCurrentShaderParam());
        break;
    default:
        return false;
    }
    if (bl)
    {
        local350 = *local350.Transpose(&local290);
    }
    parameter->SetValue(&local350, sizeof(local350), arg4);
    return true;
}

// FUNCTION: 0x004F88C0
bool __cdecl Graphics::ProvideFloatParameter(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *arg4)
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
        value = renderContext->flipbookCoord;
        break;
    case 0x13: {
        Renderer::RenderContext *rc = renderContext;
        Renderer::FBFloat32Resource *res = static_cast<Renderer::FBFloat32Resource *>(rc->GetCurrentShaderParam());
        value = res->GetValue();
        break;
    }
    default:
        return false;
    }
    parameter->SetValue(&value, 4, arg4);
    return true;
}

// FUNCTION: 0x004F8970
bool Graphics::ProvideColorParameter(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *arg4)
{
    float color[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    switch (usageId)
    {
    case 0x10:
        memcpy(color, &renderContext->externalColor, sizeof(color));
        break;
    case 0x13:
        memcpy(color, renderContext->GetCurrentShaderParam(), sizeof(color));
        break;
    default:
        return false;
    }
    parameter->SetValue(color, 0x10, arg4);
    return true;
}

// FUNCTION: 0x004F8A10
bool __cdecl Graphics::ProvideBufferParameter(int usage, bool flag, Renderer::RenderContext *renderContext, void **outData,
                                              unsigned int *outSize)
{
    switch (usage)
    {
    case 0x12:
        *outData = static_cast<GraphicsStructures::ObjectNodeMesh *>(
                       renderContext->drawnObject)
                       ->ptr1B0;
        *outSize = static_cast<GraphicsStructures::ObjectNodeMesh *>(renderContext->drawnObject)->word1B4 *
                   sizeof(Math::Float4);
        return true;
    case 0x2c: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        (g->GetCurrentScene())->GetSkyParameters(outData, outSize);
        return true;
    }
    case 0x2d: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        (g->GetCurrentScene())->GetCloudParameters(outData, outSize);
        return true;
    }
    case 0x2e: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        (g->GetCurrentScene())->GetFogParameters(outData, outSize);
        return true;
    }
    case 0x2f: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        (g->GetCurrentScene())->GetWaterFogParameters(outData, (int *)outSize);
        return true;
    }
    case 0x11: {
        Graphics::IRenderableNode *e8 = renderContext->currentNode;
        Renderer::LightState *pLVar2 = e8->GetLightState();
        if (pLVar2 != 0)
        {
            pLVar2->ProvideLightParams(renderContext->currentNode, outData,
                                       outSize, renderContext->ambientColor);
            return true;
        }
        break;
    }
    case 0x1b: {
        Renderer::LightState *pLVar2 =
            (renderContext->currentNode)
                ->GetLightState();
        if (pLVar2 != 0)
        {
            pLVar2->ProvideLightProbeIrradiance(renderContext->currentNode,
                                                outData, outSize,
                                                renderContext->ambientColor);
            return true;
        }
        break;
    }
    case 0x1c:
        SpeedTree::GetInstanceWindMatrices(renderContext->speedTreeInstance,
                                           outData, outSize);
        return true;
    case 0x1d:
        SpeedTree::GetInstanceLeafAngles(renderContext->speedTreeInstance,
                                         outData, outSize);
        return true;
    case 0x16: {
        Renderer::ShadowMaps::Partition *pvVar3 = Renderer::ShadowMaps::GetCurrentPartition();
        if (pvVar3 != 0)
        {
            *outData = &pvVar3->projectionView;
            *outSize = sizeof(pvVar3->projectionView);
            return true;
        }
        break;
    }
    case 0x19:
        *outData = &Renderer::ShadowMaps::s_shaderBuffer;
        *outSize = sizeof(Renderer::ShadowMaps::s_shaderBuffer);
        return true;
    case 0x14: {
        void *pvVar3 = renderContext->GetCurrentShaderParam();
        *outData = pvVar3;
        return true;
    }
    case 0x15: {
        Renderer::LightState *pLVar2 =
            (renderContext->currentNode)
                ->GetLightState();
        Graphics::MaterialObjectInstance *sb = renderContext->currentNode->GetMaterialInstance();
        if (pLVar2 != 0)
        {
            pLVar2->SetShaderControlBooleans(sb, flag);
        }
        Graphics::IBaseObject *owner =
            (renderContext->currentNode)->GetOwnerObject();
        GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(owner);
        sb->SetBoolean(4, flag, object->hasAppliedRemoteMaterial);
        sb->SetBoolean(5, flag, *reinterpret_cast<bool *>(&g_depthPassColorWrite));
        sb->GetShaderControlData(outData, outSize);
        return true;
    }
    }
    return false;
}

// FUNCTION: 0x004F8CE0
bool __cdecl Graphics::ProvideTextureParameter(int usage, Renderer::RenderContext *renderContext, void **outData, unsigned int *outSize)
{
    void *texture;
    switch (usage)
    {
    case 0x1a: {
        Renderer::LightState *ls = renderContext->currentNode->GetLightState();
        if (ls == 0)
            goto fail;
        ls->ProvideLightProbeCube(outData, outSize,
                                  renderContext->ambientColor);
        return true;
    }
    case 0x17:
    {
        Renderer::ShadowMaps::Partition *nearPartition = Renderer::ShadowMaps::GetNearPartition();
        if (nearPartition == 0)
            goto fail;
        texture = &nearPartition->shadowTarget->textureHandle;
    }
        break;
    case 0x18:
    {
        Renderer::ShadowMaps::Partition *farPartition = Renderer::ShadowMaps::GetFarPartition();
        if (farPartition == 0)
            goto fail;
        texture = &farPartition->shadowTarget->textureHandle;
    }
        break;
    case 0x14:
        texture = renderContext->GetCurrentShaderParam();
        break;
    case 0x31:
        texture = &static_cast<Renderer::FBRenderTargetResource *>(Renderer::GetPreallocatedResource(1))->textureHandle;
        break;
    case 0x32:
        texture = Renderer::GetColorCurveTextureRef();
        break;
    default:
        goto fail;
    }
    *outData = texture;
    *outSize = sizeof(Multithreading::SynchSafePointer<Graphics::Texture>);
    return true;
fail:
    return false;
}

// FUNCTION: 0x004F8DC0 ECBase::ECDynArray<Graphics::IAnimatableNode *>::At

// FUNCTION: 0x004F8DF0
bool __cdecl Graphics::ProvideVector4Parameter(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *arg4)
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
        pfVar2 = renderContext->GetCameraPosition();
        v = *pfVar2;
        break;
    case 0x13:
        pfVar2 = static_cast<Math::Vector4f *>(renderContext->GetCurrentShaderParam());
        v = *pfVar2;
        break;
    case 0x30:
        v.x = (float)(unsigned)Renderer::FrameBufferEffects::s_mainWidth;
        v.y = (float)(unsigned)Renderer::FrameBufferEffects::s_mainHeight;
        v.z = Renderer::FrameBufferEffects::s_viewportScaleX;
        v.w = Renderer::FrameBufferEffects::s_viewportScaleY;
        break;
    case 0x1e: {
        GraphicsStructures::Object *h = renderContext->drawnObject
                                            ->owner;
        int uVar3 = h ? h->headBaseNodeIndex : -1;
        bool valid = uVar3 >= 0;
        volatile int savedIndex = uVar3;
        if (valid)
        {
            Graphics::IAnimatableNode **piVar4 = h->boneNodes.At(uVar3);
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
    parameter->SetValue(&v, sizeof(v), arg4);
    return true;
}

// FUNCTION: 0x004F8F50
bool __cdecl Graphics::ProvideRemoteMaterialParams(int usageId, Renderer::RenderContext *renderContext, Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *arg4)
{
    static ECBase::ECDynArray<Math::VectorUA4f> s_constants(0u);
    if (usageId != 0x1f)
        return false;

    GraphicsStructures::RemoteMaterial *src = renderContext->drawnObject->owner->appliedRemoteMaterial;

    Math::VectorUA4f tint(1.0f, 1.0f, 1.0f, 1.0f);
    Math::VectorUA4f variation(1.0f, 1.0f, 1.0f, 1.0f);
    float &alpha = *(float *)&renderContext;
    alpha = 0.0f;
    float fresnelFalloff = 1.0f;
    float invertFresnel = 0.0f;
    if (src != 0)
    {
        if (src->owner != 0)
            variation = src->owner->variationTint;
        tint.Math::VectorUA4f::VectorUA4f(&src->tint);
        alpha = src->alpha;
        fresnelFalloff = src->fresnelFalloff;
        if (src->invertFresnel)
            invertFresnel = 1.0f;
        else
            invertFresnel = 0.0f;
    }

    s_constants.resize(2);

    s_constants[0].x = tint.x * variation.x;
    s_constants[0].y = tint.y * variation.y;
    s_constants[0].z = tint.z * variation.z;
    s_constants[0].w = variation.w;
    s_constants[1].x = alpha;
    s_constants[1].y = fresnelFalloff;
    s_constants[1].z = invertFresnel;
    s_constants[1].w = 1.0f;

    parameter->SetValue(s_constants.GetData(), 2 * sizeof(Math::VectorUA4f), arg4);
    return true;
}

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
            return Graphics::ProvideMatrixParameter(usage, renderContext, parameter,
                                                    passBlock);
        case 1:
            return Graphics::ProvideFloatParameter(usage, renderContext, parameter, passBlock);
        case 4:
            return Graphics::ProvideColorParameter(usage, renderContext, parameter, passBlock);
        case 2:
            return Graphics::ProvideVector4Parameter(usage, renderContext, parameter,
                                                     passBlock);
        case 7: {
            resourceSize.flag = reinterpret_cast<const bool &>(parameter->flag); // read as the bool it holds
            if (Graphics::ProvideBufferParameter(usage, resourceSize.flag, renderContext, &outData,
                                                 &resourceSize.size))
            {
                parameter->SetValue(outData, resourceSize.size, passBlock);
                return true;
            }
            return false;
        }
        case 0: {
            if (Graphics::ProvideTextureParameter(usage, renderContext, &outData,
                                                  &resourceSize.size))
            {
                parameter->SetValue(outData, resourceSize.size, passBlock);
                return true;
            }
            return false;
        }
        case 3:
            return Graphics::ProvideRemoteMaterialParams(usage, renderContext, parameter,
                                                         passBlock);
        default:
            return false;
        }
    }
    return false;
}

// FUNCTION: 0x004F9390
Multithreading::SynchSafePointer<Graphics::Material> *Graphics::MaterialObject::GetMaterialHandle()
{
    return &handle;
}
