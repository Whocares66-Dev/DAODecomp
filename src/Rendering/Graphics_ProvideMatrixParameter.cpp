// The original translation unit of the object 0x004F85D0..0x004F93A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include <new>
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
#include "Graphics/Texture.h"
#include "Math/VectorUA4f.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/EclipseUmbraCommander.h"
#include "Renderer/ShadowMaps.h"
#include "SpeedTree.h"

extern float g_sceneFocalPlane;

extern template void std::vector<Math::VectorUA4f>::resize(size_type); // 0x0046C420

// FUNCTION: 0x004F85D0
bool __cdecl Graphics::ProvideMatrixParameter(int usageId, Renderer::RenderContext *renderContext,
                                              Graphics::MaterialParam *parameter,
                                              Graphics::MaterialParameterBlock *passBlock)
{
    bool transpose = false;
    Math::Matrix4x4f matrix;
    Math::Matrix4x4f matrixResult;
    Math::Matrix4x4f temps[9];
    Math::Matrix4x4f viewPart;
    Math::Matrix4x4f translation;

    switch (usageId)
    {
    case 0x22:
        transpose = true;
    case 0x21:
        matrix = renderContext->projection;
        break;
    case 0x24:
        transpose = true;
    case 0x23:
        matrix = *renderContext->GetViewMatrix();
        break;
    case 0x26:
        transpose = true;
    case 0x25:
        matrix = *renderContext->GetViewMatrix();
        matrix = *matrix.InverseRigid(&temps[3]);
        break;
    case 2:
        transpose = true;
    case 1:
        matrix = renderContext->objectMatrix;
        break;
    case 4:
        transpose = true;
    case 3:
        matrix = renderContext->partMatrix;
        break;
    case 6:
        transpose = true;
    case 5:
        matrix = *renderContext->partMatrix.InverseRigid(&temps[8]);
        break;
    case 8:
        transpose = true;
    case 7:
        matrix = *Math::Matrix4x4f::Multiply(
            &temps[0],
            Math::Matrix4x4f::Multiply(&temps[5], &renderContext->projection, renderContext->GetViewMatrix()),
            &renderContext->partMatrix);
        break;
    case 10:
        transpose = true;
    case 9:
        matrix = *Math::Matrix4x4f::Multiply(&temps[7], renderContext->GetViewMatrix(), &renderContext->partMatrix);
        break;
    case 12:
        transpose = true;
    case 11:
        matrix = *Math::Matrix4x4f::Multiply(&temps[2], renderContext->GetViewMatrix(), &renderContext->partMatrix)
                      ->InverseRigid(&temps[1]);
        break;
    case 0x27:
        matrix = *Math::Matrix4x4f::Multiply(&temps[4], &renderContext->projection, renderContext->GetViewMatrix());
        break;
    case 14:
        transpose = true;
    case 13:
        viewPart = *Math::Matrix4x4f::Multiply(&temps[6], renderContext->GetViewMatrix(), &renderContext->partMatrix);
        translation = *Math::Matrix4x4f::GetIdentity();
        translation.row0.w = viewPart.row0.w;
        translation.row1.w = viewPart.row1.w;
        translation.row2.w = viewPart.row2.w;
        matrix = *Math::Matrix4x4f::Multiply(&matrixResult, &renderContext->projection, &translation);
        break;
    case 0x13:
        matrix = *static_cast<Math::Matrix4x4f *>(renderContext->GetCurrentShaderParam());
        break;
    default:
        return false;
    }
    if (transpose)
    {
        matrix = *matrix.Transpose(&matrixResult);
    }
    parameter->SetValue(&matrix, sizeof(matrix), passBlock);
    return true;
}

// FUNCTION: 0x004F88C0
bool __cdecl Graphics::ProvideFloatParameter(int usageId, Renderer::RenderContext *renderContext,
                                             Graphics::MaterialParam *parameter,
                                             Graphics::MaterialParameterBlock *passBlock)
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
        void *shaderParam = renderContext->GetCurrentShaderParam();
        Renderer::FBFloat32Resource *resource = static_cast<Renderer::FBFloat32Resource *>(shaderParam);
        value = resource->GetValue();
        break;
    }
    default:
        return false;
    }
    parameter->SetValue(&value, sizeof(value), passBlock);
    return true;
}

// FUNCTION: 0x004F8970
bool Graphics::ProvideColorParameter(int usageId, Renderer::RenderContext *renderContext,
                                     Graphics::MaterialParam *parameter, Graphics::MaterialParameterBlock *passBlock)
{
    float color[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    switch (usageId)
    {
    case 0x10:
        memcpy(color, &renderContext->externalColor, sizeof(color));
        break;
    case 0x13: {
        const void *shaderColor = renderContext->GetCurrentShaderParam();
        memcpy(color, shaderColor, sizeof(color));
        break;
    }
    default:
        return false;
    }
    parameter->SetValue(color, sizeof(color), passBlock);
    return true;
}

// FUNCTION: 0x004F8A10
bool __cdecl Graphics::ProvideBufferParameter(int usage, bool asFloat, Renderer::RenderContext *renderContext,
                                              void **outData, unsigned int *outSize)
{
    switch (usage)
    {
    case 0x12:
        *outData = static_cast<GraphicsStructures::ObjectNodeMesh *>(renderContext->drawnObject)->bonePalette;
        *outSize = static_cast<GraphicsStructures::ObjectNodeMesh *>(renderContext->drawnObject)->bonePaletteRowCount *
                   sizeof(Math::Float4);
        return true;
    case 0x2c: {
        Eclipse::IGraphicsInternal *graphics = g_graphics;
        graphics->GetCurrentScene()->GetSkyParameters(outData, outSize);
        return true;
    }
    case 0x2d: {
        Eclipse::IGraphicsInternal *graphics = g_graphics;
        graphics->GetCurrentScene()->GetCloudParameters(outData, outSize);
        return true;
    }
    case 0x2e: {
        Eclipse::IGraphicsInternal *graphics = g_graphics;
        graphics->GetCurrentScene()->GetFogParameters(outData, outSize);
        return true;
    }
    case 0x2f: {
        Eclipse::IGraphicsInternal *graphics = g_graphics;
        graphics->GetCurrentScene()->GetWaterFogParameters(outData, outSize);
        return true;
    }
    case 0x11: {
        Graphics::IRenderableNode *node = renderContext->currentNode;
        Renderer::LightState *lightState = node->GetLightState();
        if (lightState != 0)
        {
            lightState->ProvideLightParams(renderContext->currentNode, outData, outSize, renderContext->ambientColor);
            return true;
        }
        break;
    }
    case 0x1b: {
        Renderer::LightState *lightState = renderContext->currentNode->GetLightState();
        if (lightState != 0)
        {
            lightState->ProvideLightProbeIrradiance(renderContext->currentNode, outData, outSize,
                                                    renderContext->ambientColor);
            return true;
        }
        break;
    }
    case 0x1c:
        SpeedTree::GetInstanceWindMatrices(renderContext->speedTreeInstance, outData, outSize);
        return true;
    case 0x1d:
        SpeedTree::GetInstanceLeafAngles(renderContext->speedTreeInstance, outData, outSize);
        return true;
    case 0x16: {
        Renderer::ShadowMaps::Partition *partition = Renderer::ShadowMaps::GetCurrentPartition();
        if (partition != 0)
        {
            *outData = &partition->projectionView;
            *outSize = sizeof(partition->projectionView);
            return true;
        }
        break;
    }
    case 0x19:
        *outData = &Renderer::ShadowMaps::s_shaderBuffer;
        *outSize = sizeof(Renderer::ShadowMaps::s_shaderBuffer);
        return true;
    case 0x14:
        *outData = renderContext->GetCurrentShaderParam();
        return true;
    case 0x15: {
        Renderer::LightState *lightState = renderContext->currentNode->GetLightState();
        Graphics::MaterialObjectInstance *material = renderContext->currentNode->GetMaterialInstance();
        if (lightState != 0)
        {
            lightState->SetShaderControlBooleans(material, asFloat);
        }
        Graphics::IBaseObject *owner = renderContext->currentNode->GetOwnerObject();
        GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(owner);
        material->SetBoolean(4, asFloat, object->hasAppliedRemoteMaterial);
        material->SetBoolean(5, asFloat, g_depthPassColorWrite);
        material->GetShaderControlData(outData, outSize);
        return true;
    }
    }
    return false;
}

// FUNCTION: 0x004F8CE0
bool __cdecl Graphics::ProvideTextureParameter(int usage, Renderer::RenderContext *renderContext, void **outData,
                                               unsigned int *outSize)
{
    void *texture;
    switch (usage)
    {
    case 0x1a: {
        Renderer::LightState *lightState = renderContext->currentNode->GetLightState();
        if (lightState == 0)
            goto fail;
        lightState->ProvideLightProbeCube(outData, outSize, renderContext->ambientColor);
        return true;
    }
    case 0x17: {
        Renderer::ShadowMaps::Partition *nearPartition = Renderer::ShadowMaps::GetNearPartition();
        if (nearPartition == 0)
            goto fail;
        texture = &nearPartition->shadowTarget->textureHandle;
    }
    break;
    case 0x18: {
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
        texture = &Renderer::GetPreallocatedResource(1)->textureHandle;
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

namespace
{
struct HeadBone
{
    Graphics::IAnimatableNode *node;
    int index;
};

static inline HeadBone GetHeadBone(GraphicsStructures::Object *owner)
{
    HeadBone head;
    head.index = owner ? owner->headBaseNodeIndex : -1;
    head.node = 0;
    if (head.index >= 0)
        head.node = *owner->boneNodes.At(head.index);
    return head;
}
} // namespace

// FUNCTION: 0x004F8DF0
bool __cdecl Graphics::ProvideVector4Parameter(int usageId, Renderer::RenderContext *renderContext,
                                               Graphics::MaterialParam *parameter,
                                               Graphics::MaterialParameterBlock *passBlock)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    switch (usageId)
    {
    case 0x28:
        v = *renderContext->GetCameraPosition();
        break;
    case 0x13:
        v = *static_cast<Math::Vector4f *>(renderContext->GetCurrentShaderParam());
        break;
    case 0x30:
        v.x = (float)(unsigned)Renderer::FrameBufferEffects::s_mainWidth;
        v.y = (float)(unsigned)Renderer::FrameBufferEffects::s_mainHeight;
        v.z = Renderer::FrameBufferEffects::s_viewportScaleX;
        v.w = Renderer::FrameBufferEffects::s_viewportScaleY;
        break;
    case 0x1e: {
        const HeadBone head = GetHeadBone(renderContext->drawnObject->owner);
        if (head.node)
            head.node->GetWorldTranslation(&v.x);
        v.w = static_cast<float>(head.index);
        break;
    }
    default:
        return false;
    }
    parameter->SetValue(&v, sizeof(v), passBlock);
    return true;
}

// FUNCTION: 0x004F8F50
bool __cdecl Graphics::ProvideRemoteMaterialParams(int usageId, Renderer::RenderContext *renderContext,
                                                   Graphics::MaterialParam *parameter,
                                                   Graphics::MaterialParameterBlock *passBlock)
{
    static ECBase::ECDynArray<Math::VectorUA4f> s_constants(0u);
    if (usageId != 0x1f)
        return false;

    GraphicsStructures::RemoteMaterial *src = renderContext->drawnObject->owner->appliedRemoteMaterial;

    Math::VectorUA4f tint(1.0f, 1.0f, 1.0f, 1.0f);
    Math::VectorUA4f variation(1.0f, 1.0f, 1.0f, 1.0f);
    // The context argument is dead after the material lookup. GOG uses its slot for alpha.
    float &alpha = *new (&renderContext) float(0.0f);
    float fresnelFalloff = 1.0f;
    float invertFresnel = 0.0f;
    if (src != 0)
    {
        if (src->owner != 0)
            variation = src->owner->variationTint;
        tint.Math::VectorUA4f::VectorUA4f(&src->tint.x);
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

    parameter->SetValue(s_constants.GetData(), 2 * sizeof(Math::VectorUA4f), passBlock);
    return true;
}

// FUNCTION: 0x004F9250
bool __cdecl Graphics::ProvideShaderParameter(Graphics::MaterialParam *param, Renderer::RenderContext *renderContext,
                                              Graphics::MaterialParameterBlock *passBlock)
{
    int usage = param->usage;
    if (usage != 0)
    {
        int type = param->GetType();
        void *data = param->GetValueReference();
        renderContext->SetCurrentShaderParam(data);
        switch (type)
        {
        case 5:
            return Graphics::ProvideMatrixParameter(usage, renderContext, param, passBlock);
        case 1:
            return Graphics::ProvideFloatParameter(usage, renderContext, param, passBlock);
        case 4:
            return Graphics::ProvideColorParameter(usage, renderContext, param, passBlock);
        case 2:
            return Graphics::ProvideVector4Parameter(usage, renderContext, param, passBlock);
        case 7: {
            void *outData;
            unsigned int size;
            const bool asFloat = param->shaderControlsAsFloat;
            if (Graphics::ProvideBufferParameter(usage, asFloat, renderContext, &outData, &size))
            {
                param->SetValue(outData, size, passBlock);
                return true;
            }
            return false;
        }
        case 0: {
            void *outData;
            unsigned int size;
            if (Graphics::ProvideTextureParameter(usage, renderContext, &outData, &size))
            {
                param->SetValue(outData, size, passBlock);
                return true;
            }
            return false;
        }
        case 3:
            return Graphics::ProvideRemoteMaterialParams(usage, renderContext, param, passBlock);
        default:
            return false;
        }
    }
    return false;
}
