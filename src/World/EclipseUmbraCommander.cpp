// The original translation unit of the object 0x0045AFE0..0x0045D080 (tools/tu_map.py), functions in exe order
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
#include "Renderer/SubmissionQueueNULL.h"
#include "Renderer/IUmbraRenderer.h"
#include "Renderer/EclipseUmbraServices.h"
#include "Renderer/EclipseToolsetUmbraServices.h"
#include "Umbra/Library.h"
#include "Console/Console.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/MaterialSemantic.h"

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

// FUNCTION: 0x00ACE730 `dynamic initializer for 'g_viewState''
// FUNCTION: 0x00AD54E0 `dynamic atexit destructor for 'g_viewState''
Renderer::RenderContext g_viewState;

namespace Renderer
{
__declspec(align(16)) struct Vec4
{
    float x, y, z, w;
};

} // namespace Renderer

__declspec(align(16)) struct DistanceVec4
{
    float x, y, z, w;
    DistanceVec4()
    {
    }
    DistanceVec4(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

__forceinline DistanceVec4 TranslationOf(float *t)
{
    DistanceVec4 r;
    r.x = t[3];
    r.y = t[7];
    r.z = t[11];
    return r;
}

namespace Renderer
{
// FUNCTION: 0x0045AFE0
unsigned int GetMinOfLimits(void)
{
    unsigned int a = g_multisampleLimit;
    unsigned int b = g_multisampleRequest;
    if (a < b)
        return a;
    return b;
}

// FUNCTION: 0x0045B000
void *__cdecl GetViewState()
{
    return &g_viewState;
}

} // namespace Renderer

bool g_inUmbraDepthPass;

bool g_umbraInitialized;

bool g_umbraDrawDisabled;

Renderer::IUmbraRenderer *g_pUmbraRenderer;

Renderer::EclipseUmbraServices *g_umbraServices;

namespace Renderer
{
SubmissionQueue *g_umbraSubmissionQueue;

bool g_umbraSkippedForMultiGpu;

void InitUmbra(bool toolset);

void ShutdownUmbra();

} // namespace Renderer

// FUNCTION: 0x0045B010
void Renderer::ShutdownUmbra()
{
    if (g_umbraInitialized != false)
    {
        g_umbraInitialized = false;
        Umbra::Library::exit();
        Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();

        dev->DestroyUmbraRenderer(g_pUmbraRenderer);
        g_pUmbraRenderer = 0;
        if (g_umbraServices != 0)
        {
            delete g_umbraServices;
        }
        g_umbraServices = 0;
        if (g_umbraSubmissionQueue != 0)
        {
            delete g_umbraSubmissionQueue;
        }
        g_umbraSubmissionQueue = 0;
    }
}

// From src/Core/0x0045B080_Math_Vector4f_DistanceSquared.cpp
// FUNCTION: 0x0045B080
inline __declspec(noinline) float Math::Vector4f::DistanceSquared(const Vector4f *a, const Vector4f *b)
{
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 d = _mm_sub_ps(va, vb);
    __declspec(align(16)) float r[4];
    _mm_store_ps(r, d);
    float s = (r[1] * r[1] + r[0] * r[0]) + r[2] * r[2];
    return s;
}

extern __declspec(selectany) float(__cdecl *const g_emit_Vector4f_DistanceSquared)(
    const Math::Vector4f *, const Math::Vector4f *) = &Math::Vector4f::DistanceSquared;

namespace Renderer
{
// FUNCTION: 0x0045B0F0
bool NodePositionDistanceLess::operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b)
{
    Vec4 pb;
    Vec4 ref;
    Vec4 pa;
    ref.x = x;
    ref.y = y;
    ref.z = z;
    pa.x = 0.0f;
    pa.y = 0.0f;
    pa.z = 0.0f;
    pb.x = 0.0f;
    pb.y = 0.0f;
    pb.z = 0.0f;
    a->GetWorldPosition(&pa.x);
    b->GetWorldPosition(&pb.x);
    __m128 r = *(__m128 *)&ref;
    *(__m128 *)&ref = _mm_sub_ps(*(__m128 *)&pa, r);
    *(__m128 *)&pb = _mm_sub_ps(*(__m128 *)&pb, r);
    float dA = (ref.y * ref.y + ref.x * ref.x) + ref.z * ref.z;
    float dB = (pb.y * pb.y + pb.x * pb.x) + pb.z * pb.z;
    return dA > dB;
}

// FUNCTION: 0x0045B1E0
void __cdecl ResolveUmbraDepthPassIds(bool flag)
{
    g_umbraDrawDisabled = flag;
    ECBase::ECString depthWrite(L"DepthWrite");
    ECBase::ECString opaque(L"OpaqueDepthWrite");
    ECBase::ECString lowLod(L"DepthWriteLowLOD");
    int a = Graphics::MaterialSemantic::NameToId(depthWrite);
    int b = Graphics::MaterialSemantic::NameToId(opaque);
    int c = Graphics::MaterialSemantic::NameToId(lowLod);
    static_cast<SubmissionQueueNULL *>(g_umbraSubmissionQueue)->f8 = a;
    static_cast<SubmissionQueueNULL *>(g_umbraSubmissionQueue)->fC = b;
    static_cast<SubmissionQueueNULL *>(g_umbraSubmissionQueue)->f10 = c;
}

} // namespace Renderer

// From src/Rendering/0x0045B3B0_Renderer_TransformDistanceLess_operator.cpp
// FUNCTION: 0x0045B3B0
bool Renderer::TransformDistanceLess::operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b)
{
    DistanceVec4 self(x, y, z);
    DistanceVec4 pa3 = TranslationOf(a->GetWorldMatrix());
    DistanceVec4 pa;
    pa.x = pa3.x;
    pa.y = pa3.y;
    pa.z = pa3.z;
    DistanceVec4 pb3 = TranslationOf(b->GetWorldMatrix());
    DistanceVec4 pb;
    pb.x = pb3.x;
    pb.y = pb3.y;
    pb.z = pb3.z;
    __m128 da = _mm_sub_ps(*(__m128 *)&pa, *(__m128 *)&self);
    __m128 db = _mm_sub_ps(*(__m128 *)&pb, *(__m128 *)&self);
    DistanceVec4 va;
    DistanceVec4 vb;
    *(__m128 *)&va = da;
    *(__m128 *)&vb = db;
    float la = va.x * va.x + va.y * va.y + va.z * va.z;
    float lb = vb.x * vb.x + vb.y * vb.y + vb.z * vb.z;
    return la < lb;
}

// FUNCTION: 0x0045B4D0
void Renderer::InitUmbra(bool toolset)
{
    if (!g_umbraInitialized)
    {
        Graphics::GraphicsDriver *driver = static_cast<Graphics::GraphicsDriver *>(Graphics::GetDirectDriver());
        g_pUmbraRenderer = static_cast<IUmbraRenderer *>(driver->GetUmbraRenderer());
        if (toolset)
            g_umbraServices = new EclipseToolsetUmbraServices(g_pUmbraRenderer);
        else
            g_umbraServices = new EclipseUmbraServices(g_pUmbraRenderer);
        Umbra::Library::init(static_cast<Umbra::LibraryDefs::MatrixFormat>(0),
                             static_cast<Umbra::LibraryDefs::Configuration>(1), g_umbraServices);
        g_umbraInitialized = true;
        g_umbraSubmissionQueue = new SubmissionQueueNULL();
        ResolveUmbraDepthPassIds(false);
        Graphics::GraphicsCapabilitiesDriver *caps = driver->GetCapabilities();
        g_umbraSkippedForMultiGpu = caps->gpuCount > 1;
    }
    static_cast<Console::Console *>(Console::Console::Get())->SetField_0x7C(reinterpret_cast<int>(&g_viewState));
}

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
        if (samples > 0 || driver->GetCapabilities()->aaOverrideEnabled != 0)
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

// From src/Rendering/0x0045C190_Renderer_SetDepthPassColorWrite.cpp
extern unsigned char g_depthPassColorWrite;

namespace Renderer
{
void __cdecl SetDepthPassColorWrite(unsigned char enable);

}

// FUNCTION: 0x0045C190
void __cdecl Renderer::SetDepthPassColorWrite(unsigned char enable)
{
    if (g_depthPassColorWrite != enable)
    {
        g_depthPassColorWrite = enable;
        static ECBase::ECString s_stateNames[3] = {
            ECBase::ECString(L"DepthPass.sta"),
            ECBase::ECString(L"ColorDepthPass.sta"),
            ECBase::ECString(L"ColorDepthPassTwoSided.sta"),
        };
        ECBase::ECString *name = s_stateNames;
        for (int i = 3; i != 0; name++, --i)
        {
            Multithreading::SynchSafePointer<Graphics::MaterialState> local =
                Graphics::MaterialStateManager::Get()->FindOrLoad((ECBase::ECString *)name);
            if (local.target != 0)
            {
                Graphics::DeviceStatePair *d = local.Get()->FindDeviceState(0x20);
                if (d != 0)
                {
                    d->second = g_depthPassColorWrite ? 0xf : 0;
                }
            }
        }
    }
}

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
