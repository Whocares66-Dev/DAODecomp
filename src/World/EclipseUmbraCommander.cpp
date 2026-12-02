#include <stdlib.h>
#include <xmmintrin.h>
#include "Renderer/EclipseUmbraCommander.h"
#include "Renderer/Renderer.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Eclipse/IGraphics.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/ICamera.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/Object.h"
#include "Math/Vector4f.h"

#include "Renderer/IPartitionUmbraCommander.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/ICameraInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/RenderContext.h"
#include "Renderer/ShadowMaps.h"
#include "Umbra/Matrix4x4.h"

extern unsigned int g_multisampleRequest;
extern unsigned int g_multisampleLimit;
extern unsigned char g_finalScenePass;
extern Renderer::RenderContext g_viewState;

namespace Graphics
{
void SelectRenderThreadDriver(bool threaded);
}

template <> __declspec(noalias) void std::vector<unsigned int>::push_back(const unsigned int &value);
template <> void ECBase::ECDynArray<unsigned int>::Clear(bool release);
template <>
__declspec(noalias) void ECBase::ECDynArray<Graphics::IRenderableNode *>::GetRange(Graphics::IRenderableNode ***first,
                                                                                   Graphics::IRenderableNode ***last);

// FUNCTION: 0x0045C6C0
Renderer::EclipseUmbraCommander::EclipseUmbraCommander(void *owner)
    : Umbra::Commander(), owner((EclipseUmbraScene *)owner), v1(0), v2(0), v3(0)
{
    v1.ReserveIfAboveSize(0x200);
    v3.ReserveIfAboveSize(0x100);
    v2.ReserveIfAboveSize(0x400);
    flag = 0;
}

// FUNCTION: 0x0045C8E0
void Renderer::EclipseUmbraCommander::command(unsigned cmd)
{
    unsigned clearFlags;
    switch (cmd)
    {
    case 0:
        v2.Clear(false);
        return;
    case 0x80:
        if (!g_umbraSkippedForMultiGpu)
            g_pUmbraRenderer->BeginQuery(getOcclusionQuery()->getIndex());
        return;
    case 0x81:
        if (!g_umbraSkippedForMultiGpu)
            g_pUmbraRenderer->EndQuery(getOcclusionQuery()->getIndex());
        return;
    case 0x82:
        if (!g_umbraSkippedForMultiGpu)
        {
            int result = 0;
            bool ok = g_pUmbraRenderer->GetQueryResult(getOcclusionQuery()->getIndex(), &result,
                                                       getOcclusionQuery()->getWaitForResult());
            getOcclusionQuery()->setResult(ok, result);
        }
        else
        {
            getOcclusionQuery()->setResult(true, 1000);
        }
        return;
    case 0x83:
        if (!g_umbraSkippedForMultiGpu)
        {
            if (!flag)
            {
                g_pUmbraRenderer->BeginBatch();
                flag = 1;
            }
            g_pUmbraRenderer->DrawQuery(getOcclusionQuery());
        }
        return;
    case 0x90: {
        UserPointer *p = static_cast<UserPointer *>(getInstance()->getUserPointer());
        if (!g_umbraSkippedForMultiGpu || g_depthPassColorWrite)
        {
            if (p->node)
            {
                v1.push_back((unsigned &)p->node);
                return;
            }
            if (g_depthPassColorWrite)
            {
                GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(p->object);
                Graphics::IRenderableNode **begin;
                Graphics::IRenderableNode **end;
                ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes = object->GetRenderableNodes();
                nodes->GetRange(&begin, &end);
                for (Graphics::IRenderableNode **it = begin; it < end; ++it)
                {
                    Graphics::IRenderableNode *node = *it;
                    if (node->GetKind() == 1 && !(node->flags & 0x400))
                        v3.push_back((unsigned &)node);
                }
            }
        }
    }
        return;
    case 0xa0: {
        g_inUmbraDepthPass = true;
        if (g_rendererSceneEnabled)
        {
            Graphics::GraphicsDriver *driver = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
            if (g_depthPassColorWrite)
            {
                driver->SetClearColor(0.34463998675346375f, 0.99609375f, 0.9960841536521912f, 1.0f);
                driver->Clear(3);
            }
            else
            {
                driver->Clear(2);
            }
            if (GetMinOfLimits() > 0 || driver->GetCapabilities()->unk14)
                driver->SetRenderState(0x1e, 1);
        }
    }
        return;
    case 0xa1: {
        if (flag)
        {
            g_pUmbraRenderer->EndBatch();
            flag = 0;
        }
        Graphics::GraphicsDriver *driver = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        if (g_depthPassColorWrite)
        {
            FBRenderTargetResource *resource = (FBRenderTargetResource *)GetPreallocatedResource(1);
            driver->CopyBackBufferToSurface(resource->renderTarget, 0);
        }
        driver->SetRenderState(0x20, 0xf);
        if (g_rendererSceneEnabled && !g_umbraDrawDisabled)
        {
            clearFlags = 1;
            ((Eclipse::IGraphics *)g_graphics)->GetRenderer()->SetClearFlags(&clearFlags);
            ((Eclipse::IGraphics *)g_graphics)->GetRenderer()->Clear();
            if (((Eclipse::IGraphics *)g_graphics)->IsGameRenderingEnabled())
                FrameBufferEffects::ClearTargets();
        }
        g_inUmbraDepthPass = false;
    }
        return;
    case 0x91:
        FlushQueries();
        return;
    case 0x20: {
        const Umbra::Commander::Viewer *viewer = getViewer();
        Umbra::Matrix4x4 projection, cellToCamera;
        viewer->getProjectionMatrix(projection, (Umbra::Commander::Viewer::Handedness)2);
        viewer->getCellToCameraMatrix(cellToCamera);
        Math::Vector4f position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        Math::Vector4f forward;
        forward.x = 0.0f;
        forward.y = 0.0f;
        forward.z = 0.0f;
        Math::Vector4f up;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 0.0f;
        owner->viewCamera->GetPosition(&position.x);
        owner->viewCamera->GetForward(&forward.x);
        owner->viewCamera->GetUp(&up.x);
        Math::Vector4f target;
        target.v = _mm_add_ps(position.v, forward.v);
        g_pUmbraRenderer->SetCamera(&cellToCamera, &projection, &position, &target, &up);
    }
        return;
    case 0x30: {
        UserPointer *p = static_cast<UserPointer *>(getInstance()->getUserPointer());
        if (p->node)
        {
            if (p->node->flags & 0x400)
                return;
            Graphics::IRenderable *renderable = p->node->GetOwnerRenderable();
            GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(renderable);
            if (renderable && object)
            {
                Graphics::IBaseObject *base = object;
                if (!(base->GetFlags() & 0x20) && p->node->GetKind() != 0x15)
                    base->SetFlagBits(0x20);
            }
            v2.push_back((unsigned &)p->node);
        }
        else
        {
            GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(p->object);
            if ((object->GetFlags() & 1) && !(object->GetFlags() & 2))
            {
                object->SetFlagBits(0x20);
                Graphics::IRenderableNode **begin;
                Graphics::IRenderableNode **end;
                object->GetRenderableNodes()->GetRange(&begin, &end);
                for (Graphics::IRenderableNode **it = begin; it < end; ++it)
                {
                    if (!((*it)->flags & 0x400) && (*it)->GetKind() != 0x15)
                        v2.push_back((unsigned &)*it);
                }
            }
        }
    }
        return;
    case 0x60: {
        wchar_t text[254];
        const char *message = getTextMessage();
        mbstowcs(text, message, 255);
    }
        return;
    case 0x62: {
        Vector3f points[2];
        Math::Vector4f color;
        color.x = 0.0f;
        color.y = 0.0f;
        color.z = 0.0f;
        color.w = 0.0f;
        getLine3D(*reinterpret_cast<Umbra::Vector3 *>(points), *reinterpret_cast<Umbra::Vector3 *>(points + 1),
                  *reinterpret_cast<Umbra::Vector4 *>(&color));
        g_pUmbraRenderer->DrawLine(points, points + 1, &color);
    }
        return;
    }
}

template <> __declspec(noalias) void ECBase::ECDynArray<unsigned int>::GetRange(unsigned int **, unsigned int **);

// FUNCTION: 0x0045BDB0
void Renderer::EclipseUmbraCommander::DrawVisible()
{
    if (!g_umbraDrawDisabled)
    {
        unsigned int *begin;
        unsigned int *end;
        Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetCurrentDriver());
        unsigned int samples = g_multisampleLimit;
        if (samples >= g_multisampleRequest)
            samples = g_multisampleRequest;
        if (samples > 0 || driver->GetCapabilities()->unk14 != 0)
            driver->SetRenderState(0x1e, 1);

        Graphics::ISceneInstance *scene = static_cast<Eclipse::IGraphics *>(g_graphics)->GetCurrentScene();
        ICameraInternal *view = static_cast<ICameraInternal *>(ResolveCamera(scene->GetCamera()));
        LightManagerDefault *lights = static_cast<LightManagerDefault *>(scene->GetManager(1));
        lights->BeginUpdate(scene, view);
        v2.GetRange(&begin, &end);
        for (unsigned int *it = begin; it < end; ++it)
            lights->ChooseLightsOf(reinterpret_cast<LightSourceObject *>(*it));
        if (ShadowMaps::IsEnabled())
            ShadowMaps::CollectCasters(&v2);

        SubmissionQueue *queue = view->GetSubmissionQueue(0);
        queue->Clear();
        queue->AddAll(&v2);
        queue->Render(&g_viewState);
        g_pUmbraRenderer->FlushLines();
        driver->SetRenderState(0x1e, 0);
    }
}

// FUNCTION: 0x0045BEE0
void Renderer::EclipseUmbraCommander::DrawVisibleOnDirectDriver()
{
    if (g_finalScenePass)
    {
        Graphics::SelectRenderThreadDriver(true);
    }
    DrawVisible();
}
