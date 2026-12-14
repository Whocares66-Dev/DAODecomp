// The original translation unit of the object 0x0045AFE0..0x0045D080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "Math/MathEpsilon.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <d3dx9math.h>
#include <new>
#include "Renderer/EclipseUmbraCommander.h"
#include "Renderer/Renderer.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Eclipse/IGraphics.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/ICamera.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/Object.h"
#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"
#include "Renderer/IPartitionUmbraCommander.h"
#include "Renderer/EclipseUmbraScene.h"
#include "Renderer/ICameraInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/RenderContext.h"
#include "Renderer/ShadowMaps.h"
#include "Umbra/Matrix4x4.h"
#include "Renderer/SubmissionQueueNULL.h"
#include "Renderer/IUmbraRenderer.h"
#include "Renderer/EclipseUmbraServices.h"
#include "Renderer/EclipseToolsetUmbraServices.h"
#include "Umbra/Library.h"
#include "Console/Console.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/DeviceState.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/SubmissionQueue.h"
#include "Renderer/TransformDistanceLess.h"
#include "Renderer/NodePositionDistanceLess.h"
#include <algorithm>
#include <math.h>
#include "ECBase/ECDynArray.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4fDistance.h"

extern unsigned int g_multisampleRequest;

extern unsigned int g_multisampleLimit;

extern unsigned char g_finalScenePass;

extern Renderer::RenderContext g_viewState;

// FUNCTION: 0x00ACE730 `dynamic initializer for 'g_viewState''
// FUNCTION: 0x00AD54E0 `dynamic atexit destructor for 'g_viewState''
Renderer::RenderContext g_viewState;

inline Vector3f TranslationOf(const Math::Matrix4x4f &matrix)
{
    return Vector3f(matrix.m[3], matrix.m[7], matrix.m[11]);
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
RenderContext *__cdecl GetViewState()
{
    return &g_viewState;
}

} // namespace Renderer

// Non-COMDAT .bss globals (VC8 lays out file-scope .bss in reverse order -> GOG 0x00C1EBF0..0x00C1EBFC)
Renderer::IUmbraRenderer *g_pUmbraRenderer;
Renderer::EclipseUmbraServices *g_umbraServices;

namespace Renderer
{
bool g_umbraSkippedForMultiGpu;
}

bool g_umbraDrawDisabled;
bool g_umbraInitialized;
bool g_inUmbraDepthPass;

namespace Renderer
{
SubmissionQueueNULL *g_umbraSubmissionQueue;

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

// FUNCTION: 0x0045B080 Math::Vector4f::DistanceSquared

extern __declspec(selectany) float(__cdecl *const g_emit_Vector4f_DistanceSquared)(
    const Math::Vector4f *, const Math::Vector4f *) = &Math::Vector4f::DistanceSquared;

namespace Renderer
{
void __cdecl ResolveUmbraDepthPassIds(bool flag);

// FUNCTION: 0x0045B0F0
bool NodePositionDistanceLess::operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b)
{
    Math::Vector4f pb;
    Math::Vector4f ref;
    Math::Vector4f pa;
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
    __m128 r = ref.v;
    ref.v = _mm_sub_ps(pa.v, r);
    pb.v = _mm_sub_ps(pb.v, r);
    float dA = (ref.y * ref.y + ref.x * ref.x) + ref.z * ref.z;
    float dB = (pb.y * pb.y + pb.x * pb.x) + pb.z * pb.z;
    return dA > dB;
}

} // namespace Renderer

// FUNCTION: 0x0045B1E0
void __cdecl Renderer::ResolveUmbraDepthPassIds(bool flag)
{
    g_umbraDrawDisabled = flag;
    ECBase::ECString depthWrite(L"DepthWrite");
    ECBase::ECString opaque(L"OpaqueDepthWrite");
    ECBase::ECString lowLod(L"DepthWriteLowLOD");
    int depthWriteId = Graphics::MaterialSemantic::NameToId(depthWrite);
    int opaqueDepthWriteId = Graphics::MaterialSemantic::NameToId(opaque);
    int depthWriteLowLodId = Graphics::MaterialSemantic::NameToId(lowLod);
    g_umbraSubmissionQueue->depthWriteId = depthWriteId;
    g_umbraSubmissionQueue->opaqueDepthWriteId = opaqueDepthWriteId;
    g_umbraSubmissionQueue->depthWriteLowLodId = depthWriteLowLodId;
}

// FUNCTION: 0x0045B2E0 std::_Med3<Graphics::IRenderableNode * *,Renderer::NodePositionDistanceLess>
// FUNCTION: 0x0045B350 std::_Push_heap<Graphics::IRenderableNode * *,int,Graphics::IRenderableNode *,Renderer::NodePositionDistanceLess>

// From src/Rendering/0x0045B3B0_Renderer_TransformDistanceLess_operator.cpp
// FUNCTION: 0x0045B3B0
bool Renderer::TransformDistanceLess::operator()(Graphics::IRenderableNode *a, Graphics::IRenderableNode *b)
{
    Math::Vector4f self(x, y, z);
    const Vector3f pa3 = TranslationOf(*a->GetWorldMatrix());
    Math::Vector4f pa(pa3.x, pa3.y, pa3.z);
    const Vector3f pb3 = TranslationOf(*b->GetWorldMatrix());
    Math::Vector4f pb(pb3.x, pb3.y, pb3.z);
    Math::Vector4f va(_mm_sub_ps(pa.v, self.v));
    Math::Vector4f vb(_mm_sub_ps(pb.v, self.v));
    float la = va.x * va.x + va.y * va.y + va.z * va.z;
    float lb = vb.x * vb.x + vb.y * vb.y + vb.z * vb.z;
    return la < lb;
}

// FUNCTION: 0x0045B4D0
void Renderer::InitUmbra(bool toolset)
{
    if (!g_umbraInitialized)
    {
        Graphics::GraphicsDriver *driver = Graphics::GetDirectDriver();
        g_pUmbraRenderer = driver->GetUmbraRenderer();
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
    Console::Console::Get()->SetField_0x7C(&g_viewState);
}

// FUNCTION: 0x0045B610 std::_Median<Graphics::IRenderableNode * *,Renderer::NodePositionDistanceLess>
// FUNCTION: 0x0045B720 std::_Med3<Graphics::IRenderableNode * *,Renderer::TransformDistanceLess>
// FUNCTION: 0x0045B790 std::_Adjust_heap<Graphics::IRenderableNode * *,int,Graphics::IRenderableNode *,Renderer::NodePositionDistanceLess>
// FUNCTION: 0x0045B820 std::_Push_heap<Graphics::IRenderableNode * *,int,Graphics::IRenderableNode *,Renderer::TransformDistanceLess>
// FUNCTION: 0x0045B880 std::_Insertion_sort<Graphics::IRenderableNode * *,Renderer::TransformDistanceLess>
// FUNCTION: 0x0045B930 std::_Unguarded_partition<Graphics::IRenderableNode * *,Renderer::NodePositionDistanceLess>
// FUNCTION: 0x0045BB00 std::_Insertion_sort<Graphics::IRenderableNode * *,Renderer::NodePositionDistanceLess>
// FUNCTION: 0x0045BBB0 std::_Median<Graphics::IRenderableNode * *,Renderer::TransformDistanceLess>
// FUNCTION: 0x0045BCC0 std::_Make_heap<Graphics::IRenderableNode * *,int,Graphics::IRenderableNode *,Renderer::NodePositionDistanceLess>
// FUNCTION: 0x0045BD20 std::_Adjust_heap<Graphics::IRenderableNode * *,int,Graphics::IRenderableNode *,Renderer::TransformDistanceLess>

// FUNCTION: 0x0045BDB0
void Renderer::EclipseUmbraCommander::DrawVisible()
{
    if (!g_umbraDrawDisabled)
    {
        Graphics::IRenderableNode **begin;
        Graphics::IRenderableNode **end;
        Graphics::GraphicsDriver *driver = Graphics::GetCurrentDriver();
        unsigned int samples = g_multisampleLimit;
        if (samples >= g_multisampleRequest)
            samples = g_multisampleRequest;
        if (samples > 0 || driver->GetCapabilities()->aaOverrideEnabled != 0)
            driver->SetRenderState(Graphics::DS_MULTISAMPLEANTIALIAS, 1);

        Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
        ICameraInternal *view = ResolveCamera(scene->GetCamera());
        LightManagerDefault *lights = static_cast<LightManagerDefault *>(scene->GetManager(1));
        lights->BeginUpdate(scene, view);
        visibleNodes.GetRange(&begin, &end);
        for (Graphics::IRenderableNode **it = begin; it < end; ++it)
            lights->ChooseLightsOf(*it);
        if (ShadowMaps::IsEnabled())
            ShadowMaps::CollectCasters(&visibleNodes);

        SubmissionQueue *queue = view->GetSubmissionQueue(0);
        queue->Clear();
        queue->AddAll(&visibleNodes);
        queue->Render(&g_viewState);
        g_pUmbraRenderer->FlushLines();
        driver->SetRenderState(Graphics::DS_MULTISAMPLEANTIALIAS, 0);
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
bool g_depthPassColorWrite = true;

// FUNCTION: 0x0045BF00 std::_Unguarded_partition<Graphics::IRenderableNode * *,Renderer::TransformDistanceLess>
// FUNCTION: 0x0045C0D0 std::_Make_heap<Graphics::IRenderableNode * *,int,Graphics::IRenderableNode *,Renderer::TransformDistanceLess>
// FUNCTION: 0x0045C130 std::_Sort_heap<Graphics::IRenderableNode * *,Renderer::NodePositionDistanceLess>

// FUNCTION: 0x0045C190
void __cdecl Renderer::SetDepthPassColorWrite(bool enable)
{
    if (g_depthPassColorWrite != enable)
    {
        g_depthPassColorWrite = enable;
        // FUNCTION: 0x00AD54C0 `dynamic atexit destructor for 's_stateNames''
        static ECBase::ECString s_stateNames[3] = {
            ECBase::ECString(L"DepthPass.sta"),
            ECBase::ECString(L"ColorDepthPass.sta"),
            ECBase::ECString(L"ColorDepthPassTwoSided.sta"),
        };
        ECBase::ECString *name = s_stateNames;
        for (int i = 3; i != 0; name++, --i)
        {
            Multithreading::SynchSafePointer<Graphics::MaterialState> local =
                Graphics::MaterialStateManager::Get()->FindOrLoad(name);
            if (local.target != 0)
            {
                Graphics::DeviceStatePair *d = local.Get()->FindDeviceState(Graphics::DS_COLORWRITEMASK);
                if (d != 0)
                {
                    d->second = g_depthPassColorWrite ? D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
                                                            D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA
                                                      : 0;
                }
            }
        }
    }
}

// FlushQueries' two sorts; the std::sort helpers they instantiate sit before this object's
// constructor in the exe (0x0045B2E0..0x0045C650), emitted here as their only user.
// FUNCTION: 0x0045C2C0 std::_Sort_heap<Graphics::IRenderableNode * *,Renderer::TransformDistanceLess>
// FUNCTION: 0x0045C320 std::_Sort<Graphics::IRenderableNode * *,int,Renderer::NodePositionDistanceLess>
// FUNCTION: 0x0045C480 std::_Sort<Graphics::IRenderableNode * *,int,Renderer::TransformDistanceLess>

// FUNCTION: 0x0045C5E0 ECBase::ECDynArray<Graphics::IRenderableNode*>::Sort<Renderer::NodePositionDistanceLess>
// FUNCTION: 0x0045C650 ECBase::ECDynArray<Graphics::IRenderableNode*>::Sort<Renderer::TransformDistanceLess>

// FUNCTION: 0x0045C6C0
Renderer::EclipseUmbraCommander::EclipseUmbraCommander(EclipseUmbraScene *owner)
    : Umbra::Commander(), owner(owner), queryNodes(0), visibleNodes(0), queryObjectNodes(0)
{
    queryNodes.ReserveIfAboveSize(0x200);
    queryObjectNodes.ReserveIfAboveSize(0x100);
    visibleNodes.ReserveIfAboveSize(0x400);
    batchOpen = 0;
}

extern Eclipse::IGraphicsInternal *g_graphics;

// From src/World/0x0045C7C0_Renderer_EclipseUmbraCommander_FlushQueries.cpp
// FUNCTION: 0x0045C7C0
void Renderer::EclipseUmbraCommander::FlushQueries()
{
    if (batchOpen != 0)
    {
        g_pUmbraRenderer->EndBatch();
        batchOpen = 0;
    }
    if (queryNodes.IsEmpty() && queryObjectNodes.IsEmpty())
    {
        return;
    }
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *node = scene->GetCamera();
    Graphics::ICamera *cam = ::Renderer::ResolveCamera(node);
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    cam->GetPosition(&pos.x);
    queryNodes.Sort(::Renderer::TransformDistanceLess(pos));
    queryObjectNodes.Sort(::Renderer::NodePositionDistanceLess(pos));
    ::Renderer::g_umbraSubmissionQueue->Clear();
    ::Renderer::g_umbraSubmissionQueue->AddAll(&queryNodes);
    ::Renderer::g_umbraSubmissionQueue->AddAll(&queryObjectNodes);
    ::Renderer::g_umbraSubmissionQueue->Render(&g_viewState);
    queryNodes.Clear(false);
    queryObjectNodes.Clear(false);
}

// The camera vectors are consumed here. Capture xyz before starting a D3DXVECTOR3
// in the same storage used for the aligned camera calculation.
static inline D3DXVECTOR3 *CameraXYZ(Math::Vector4f &v)
{
    const float x = v.x, y = v.y, z = v.z;
    return new (&v) D3DXVECTOR3(x, y, z);
}

static inline UserPointer *GetInstanceUser(const Umbra::Commander::Instance *instance)
{
    return static_cast<UserPointer *>(instance->getUserPointer());
}

static inline GraphicsStructures::Object *BoundObject(const UserPointer *user)
{
    return static_cast<GraphicsStructures::Object *>(user->object);
}

// FUNCTION: 0x0045C8E0
void Renderer::EclipseUmbraCommander::command(unsigned cmd)
{
    unsigned clearFlags;
    switch (cmd)
    {
    case 0:
        visibleNodes.Clear(false);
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
            if (!batchOpen)
            {
                g_pUmbraRenderer->BeginBatch();
                batchOpen = 1;
            }
            g_pUmbraRenderer->DrawQuery(getOcclusionQuery());
        }
        return;
    case 0x90: {
        UserPointer *p = GetInstanceUser(getInstance());
        if (!g_umbraSkippedForMultiGpu || g_depthPassColorWrite)
        {
            if (p->node)
            {
                queryNodes.push_back(p->node);
                return;
            }
            if (g_depthPassColorWrite)
            {
                Graphics::IRenderableNode **begin, **end;
                ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes = BoundObject(p)->GetRenderableNodes();
                nodes->GetRange(&begin, &end);
                for (Graphics::IRenderableNode **it = begin; it < end; ++it)
                {
                    Graphics::IRenderableNode *node = *it;
                    if (node->GetKind() == 1 && !(node->flags & 0x400))
                        queryObjectNodes.push_back(node);
                }
            }
        }
    }
        return;
    case 0xa0: {
        g_inUmbraDepthPass = true;
        if (g_rendererSceneEnabled)
        {
            Graphics::GraphicsDriver *driver = Graphics::GetCurrentDriver();
            if (g_depthPassColorWrite)
            {
                driver->SetClearColor(0.34463998675346375f, 0.99609375f, 0.9960841536521912f, 1.0f);
                driver->Clear(D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER);
            }
            else
            {
                driver->Clear(D3DCLEAR_ZBUFFER);
            }
            if (GetMinOfLimits() > 0 || driver->GetCapabilities()->aaOverrideEnabled)
                driver->SetRenderState(Graphics::DS_MULTISAMPLEANTIALIAS, 1);
        }
    }
        return;
    case 0xa1: {
        if (batchOpen)
        {
            g_pUmbraRenderer->EndBatch();
            batchOpen = 0;
        }
        Graphics::GraphicsDriver *driver = Graphics::GetCurrentDriver();
        if (g_depthPassColorWrite)
        {
            FBRenderTargetResource *resource = GetPreallocatedResource(1);
            driver->CopyBackBufferToSurface(resource->renderTarget, 0);
        }
        driver->SetRenderState(Graphics::DS_COLORWRITEMASK, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN |
                                                                D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);
        if (g_rendererSceneEnabled && !g_umbraDrawDisabled)
        {
            clearFlags = D3DCLEAR_TARGET;
            g_graphics->GetRenderer()->SetClearFlags(&clearFlags);
            g_graphics->GetRenderer()->Clear();
            if (g_graphics->IsGameRenderingEnabled())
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
        Math::Vector4f position(0.0f, 0.0f, 0.0f);
        Math::Vector4f forward(0.0f, 0.0f, 0.0f);
        Math::Vector4f up(0.0f, 0.0f, 0.0f);
        owner->viewCamera->GetPosition(&position.x);
        owner->viewCamera->GetForward(&forward.x);
        owner->viewCamera->GetUp(&up.x);
        Math::Vector4f target(_mm_add_ps(position.v, forward.v));
        g_pUmbraRenderer->SetCamera(&cellToCamera, &projection, CameraXYZ(position), CameraXYZ(target), CameraXYZ(up));
    }
        return;
    case 0x30: {
        UserPointer *p = GetInstanceUser(getInstance());
        if (p->node)
        {
            if (p->node->flags & 0x400)
                return;
            GraphicsStructures::Object *object =
                static_cast<GraphicsStructures::Object *>(p->node->GetOwnerRenderable());
            if (object && !(object->GetFlags() & 0x20) && p->node->GetKind() != 0x15)
                object->SetFlagBits(0x20);
            visibleNodes.push_back(p->node);
        }
        else
        {
            GraphicsStructures::Object *object = BoundObject(p);
            if ((object->GetFlags() & 1) && !(object->GetFlags() & 2))
            {
                object->SetFlagBits(0x20);
                Graphics::IRenderableNode **begin;
                Graphics::IRenderableNode **end;
                object->GetRenderableNodes()->GetRange(&begin, &end);
                for (Graphics::IRenderableNode **it = begin; it < end; ++it)
                {
                    if (!((*it)->flags & 0x400) && (*it)->GetKind() != 0x15)
                        visibleNodes.push_back(*it);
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
        __declspec(align(16)) Umbra::Vector4 color(0.0f, 0.0f, 0.0f, 0.0f);
        getLine3D(UmbraLinePoint(points[0]), UmbraLinePoint(points[1]), color);
        g_pUmbraRenderer->DrawLine(&points[0], &points[1], &color);
    }
        return;
    }
}
