// The original translation unit of the object 0x0045C6C0..0x0045D080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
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
#include "ECBase/ECDynArrayOps.h"

extern unsigned int g_multisampleRequest;

extern unsigned int g_multisampleLimit;

extern unsigned char g_finalScenePass;

extern Renderer::RenderContext g_viewState;

namespace Graphics
{
void SelectRenderThreadDriver(bool threaded);

}

#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/SubmissionQueue.h"
#include "Renderer/TransformDistanceLess.h"
#include "Renderer/NodePositionDistanceLess.h"
#include <algorithm>
#include "CCArea.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "World.h"
#include <math.h>
#include "ECBase/ECDynArray.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Physics/IPhysicsScene.h"
#include "Math/Sphere.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

template <class T> template <class Pred> void ECBase::ECDynArray<T>::Sort(const Pred &pred)
{
    std::sort(this->begin(), this->end(), pred);
}

#include "Renderer/FrameBufferInstruction.h"

// FlushQueries' two sorts; the std::sort helpers they instantiate sit before this object's
// constructor in the exe (0x0045B2E0..0x0045C650), emitted here as their only user.
// FUNCTION: 0x0045C5E0 ECBase::ECDynArray<Graphics::IRenderableNode*>::Sort<Renderer::NodePositionDistanceLess>
// FUNCTION: 0x0045C650 ECBase::ECDynArray<Graphics::IRenderableNode*>::Sort<Renderer::TransformDistanceLess>

// FUNCTION: 0x0045C6C0
Renderer::EclipseUmbraCommander::EclipseUmbraCommander(void *owner)
    : Umbra::Commander(), owner((EclipseUmbraScene *)owner), v1(0), v2(0), v3(0)
{
    v1.ReserveIfAboveSize(0x200);
    v3.ReserveIfAboveSize(0x100);
    v2.ReserveIfAboveSize(0x400);
    flag = 0;
}

template __declspec(noinline) bool std::vector<Graphics::IRenderableNode *>::empty() const;

namespace Renderer
{
extern SubmissionQueue *g_umbraSubmissionQueue;

}

extern Eclipse::IGraphicsInternal *g_graphics;

// From src/World/0x0045C7C0_Renderer_EclipseUmbraCommander_FlushQueries.cpp
// FUNCTION: 0x0045C7C0
void Renderer::EclipseUmbraCommander::FlushQueries()
{
    if (flag != 0)
    {
        g_pUmbraRenderer->EndBatch();
        flag = 0;
    }
    if (v1.empty() && v3.empty())
    {
        return;
    }
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    void *node = scene->GetCamera();
    Graphics::ICamera *cam = (Graphics::ICamera *)::Renderer::ResolveCamera(node);
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    cam->GetPosition(&pos.x);
    v1.Sort(::Renderer::TransformDistanceLess(pos));
    v3.Sort(::Renderer::NodePositionDistanceLess(pos));
    ::Renderer::g_umbraSubmissionQueue->Clear();
    ::Renderer::g_umbraSubmissionQueue->AddAll(&v1);
    ::Renderer::g_umbraSubmissionQueue->AddAll(&v3);
    ::Renderer::g_umbraSubmissionQueue->Render(&g_viewState);
    v1.Clear(false);
    v3.Clear(false);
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
                v1.push_back(p->node);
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
                        v3.push_back(node);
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
            if (GetMinOfLimits() > 0 || driver->GetCapabilities()->aaOverrideEnabled)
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

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// From
// src/Rendering/0x0045D070_Renderer_FrameBufferInstruction_FrameBufferInstruction.cpp
// FUNCTION: 0x0045D070 Renderer::FrameBufferInstruction::~FrameBufferInstruction

// The default type is the float-assignment instruction (0). Keeping this
// constructor out of line also emits the base vftable and inline destructor.
Renderer::FrameBufferInstruction::FrameBufferInstruction() : enabled(0), unk8(0)
{
}
