#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Renderer/LightManagerDefault.h"
#include "Stub.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "GraphicsStructures/SceneCamera.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Renderer/RenderCommandProcessorTask.h"
#include "Eclipse/UpdateAndRenderLoadingGUITask.h"
#include "EclipseGame.h"
#include "Eclipse/IGraphics.h"
#include "Console/Console.h"
#include "GUI/ScaleformManager.h"
#include "PtrVector.h"
#include "Renderer/Renderer.h"
#include "Renderer/ScaleformRenderer.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"

extern unsigned int g_streamingThreadId;

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}


namespace Multithreading {
DWORD GetCurrentThreadId();
}


template<> std::vector<ECBase::ECString>::size_type std::vector<ECBase::ECString>::size() const;

namespace Graphics {
class MaterialObjectInstance
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void DrawWith(void* mesh, void* view, int flag);
};
}


namespace Renderer {
void* __cdecl GetViewState();
}


namespace Graphics {
class MaterialPass
{
public:
    static void ResetFrameStat();
    static void ResetParameterPool();
};
}


namespace GraphicsStructures {
void AdvanceFrameStamp();
}


namespace FacialAnimation {
class FacialAnimationManager
{
public:
    static FacialAnimationManager* Get();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13(double value);
    virtual void slot14();
};
}


inline Eclipse::IGraphics::~IGraphics() { }

extern int g_lastAppliedMaterialPass;

namespace Renderer {
void* GetViewState();
}


class Renderable
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(void* v);
};

class Overlay
{
public:
    virtual void s0(void* a, void* b);
};

class Ctx
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual Graphics::ISceneInstance* s22();
    virtual void s23();
    virtual void s24();
    virtual Renderable* s25(int x);
};

extern GUI::ScaleformManager* g_scaleformManager;

extern double g_aspectRatioSixteenByNine;

class RectTarget
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void SetRect(int a, int b, int c, int d);
};

class Flagged
{
public:
    char pad0[0x24];
    unsigned char flag;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
};

namespace Graphics {
void SetForceSimplePixelShader(bool value);
}


namespace Eclipse {
class GraphicsSubobject
{
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void* GetMoviePlayerObject();
};
}


extern unsigned char g_gameRenderingEnabled;

namespace TexManager {
void EnableAsyncLoading();
}


namespace TexManager {
void EnableTexturePool();
}


namespace Renderer {
class PresentTarget
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6(void* a, void* b, void* c, void* d, void* e);
};
}


namespace GraphicsStructures {
void* __cdecl CreateBoxPrimitive(
    void* corner, void* size, int physics, int ownerId, int flagA, int flagB, float lifetime);
}


namespace GraphicsStructures {
void* __cdecl CreateTriangleMeshPrimitive(int primitiveType, void* points, void* colours, int physics);
}


namespace Renderer {
namespace ShadowMaps {
void SetEnabled(bool enabled);
}
}


extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Graphics {
class ISceneInstance;
}


__forceinline int ObjectCount(const std::vector<Graphics::IBaseObject*>& v)
{
    return (int)v.size();
}

__forceinline Graphics::IBaseObject*& ObjectFront(std::vector<Graphics::IBaseObject*>& v)
{
    return *v.begin();
}

__forceinline Graphics::IBaseObject** ObjectBegin(std::vector<Graphics::IBaseObject*>& v)
{
    return ObjectCount(v) ? &ObjectFront(v) : 0;
}

__forceinline Graphics::IBaseObject** ObjectEnd(std::vector<Graphics::IBaseObject*>& v)
{
    return ObjectCount(v) ? &*(v.end() - 1) + 1 : 0;
}

namespace Renderer {
void SelectDepthPath();
}


class SceneDataSink
{
public:
    virtual void s0();
    virtual void s1();
    virtual void Slot2(void* a, void* b, bool c);
};

class RenderableItem
{
public:
    virtual void s0();
    virtual void s1();
    virtual void Draw();
};

template <>
void ECBase::ECDynArray<IGameRenderOperation*>::GetRange(IGameRenderOperation*** first, IGameRenderOperation*** last);

namespace Renderer {
class EndFrameTask
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
};
}


namespace Core {
class Core
{
public:
    template <class T> void VectorRemoveValue(const T& value);
};
}


// FUNCTION: 0x005272F0
void Eclipse::IGraphicsInternal::ApplySceneLightQuality(Graphics::ISceneInstance* scene)
{
    void* manager = scene->GetManager(1);
    if (manager != 0)
        ((Renderer::LightManagerDefault*)manager)->ApplyQuality();
}

// From src/Rendering/0x00527320_Eclipse_IGraphicsInternal_DrawOverlaySceneAndConsole.cpp
// FUNCTION: 0x00527320
void Eclipse::IGraphicsInternal::DrawOverlaySceneAndConsole()
{
    g_lastAppliedMaterialPass = 0;
    Ctx* ctx = ((Ctx*)(((Stub*)scene58)->GetDword_0xC0()));
    Graphics::ISceneInstance* scene = ctx->s22();
    if (scene != 0) {
        Graphics::ICamera* view = (Graphics::ICamera*)((Stub*)scene)->GetDword_0xC0();
        if (scene->SubmitOverlayRenderables(view)) {
            ((Overlay*)overlay60)->s0(view, Renderer::GetViewState());
            Ctx* ctx2 = ((Ctx*)(((Stub*)scene)->GetDword_0xC0()));
            Renderable* r = ctx2->s25(0);
            void** slot = (*(void***)r) + 4;
            void* v = Renderer::GetViewState();
            (*(void(__thiscall**)(void*, void*))slot)(r, v);
        }
    }
    Console::Console* console = (Console::Console*)Console::Console::Get();
    console->Update();
}

// From src/Rendering/0x005273B0_Eclipse_IGraphicsInternal_BeginPillarbox.cpp
// FUNCTION: 0x005273B0
void Eclipse::IGraphicsInternal::BeginPillarbox()
{
    if (scene58 != 0 && ((Stub*)scene58)->GetDword_0xC0() != 0) {
        unsigned height = field54;
        if (height > 0) {
            unsigned w = field50;
            float h = (float)height;
            float r = (float)w / h;
            if (r > g_aspectRatioSixteenByNine) {
                pillarboxOn = 1;
                int width = (int)(h * 16.0 / 9.0);
                int x = (int)(w >> 1) - width / 2;
                RectTarget* t = (RectTarget*)((Stub*)scene58)->GetDword_0xC0();
                t->SetRect(x, 0, width, height);
                if (fieldF0 != 0) {
                    ((Flagged*)fieldF0)->flag = 1;
                    ((Flagged*)fieldF0)->unk28 = x;
                    ((Flagged*)fieldF0)->unk2C = 0;
                    ((Flagged*)fieldF0)->unk30 = width;
                    ((Flagged*)fieldF0)->unk34 = height;
                }
                if (g_scaleformManager != 0) {
                    g_scaleformManager->UpdateAllLayouts();
                }
            }
        }
    }
}

// From src/Rendering/0x005274C0_Eclipse_IGraphicsInternal_EndPillarbox.cpp
// FUNCTION: 0x005274C0
void Eclipse::IGraphicsInternal::EndPillarbox()
{
    if (pillarboxOn != 0) {
        if (scene58 != 0) {
            if (((Stub*)scene58)->GetDword_0xC0() != 0) {
                RectTarget* t = (RectTarget*)((Stub*)scene58)->GetDword_0xC0();
                t->SetRect(0, 0, field50, field54);
            }
        }
        if (fieldF0 != 0) {
            ((Flagged*)fieldF0)->flag = 0;
        }
        if (g_scaleformManager != 0) {
            g_scaleformManager->UpdateAllLayouts();
        }
        pillarboxOn = 0;
    }
}

// From src/Rendering/0x00527520_Eclipse_IGraphicsInternal_CreateScene.cpp
// FUNCTION: 0x00527520
Graphics::ISceneInstance* Eclipse::IGraphicsInternal::CreateScene()
{
    return Graphics::ISceneInstance::Create(false);
}

// From src/Rendering/0x00527530_Eclipse_IGraphicsInternal_CreateSceneCamera.cpp
// FUNCTION: 0x00527530
void* Eclipse::IGraphicsInternal::CreateSceneCamera(void* name)
{
    return new GraphicsStructures::SceneCamera(static_cast<const ECBase::ECString*>(name), false, 0);
}

// From src/Rendering/0x005275B0_Eclipse_IGraphicsInternal_DestroyScene.cpp
// FUNCTION: 0x005275B0
void Eclipse::IGraphicsInternal::DestroyScene(Graphics::ISceneInstance* scene)
{
    Graphics::ISceneInstance::Destroy(scene);
}

// From src/Rendering/0x005275C0_Eclipse_IGraphicsInternal_CreateModelNodeFromFile.cpp
// FUNCTION: 0x005275C0
void* Eclipse::IGraphicsInternal::CreateModelNodeFromFile(void* name, void* a2, void* a3, int a4, int a5, int a6)
{
    void* result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId) {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObjectDirect(
            name, a2, (Graphics::IBaseObject*)a3, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a4, a5, a6);
    } else {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObject(
            name, a2, (int)a3, a4, a5, a6);
    }
    if (result != 0)
        return result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId) {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObjectDirect(
            (void*)&(*(const ECBase::ECString*)name + L".mmh"), a2, (Graphics::IBaseObject*)a3, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a4, a5, a6);
    } else {
        result = GraphicsStructures::GraphicsStructuresManager::Get()->CreateCrustObject(
            (void*)&(*(const ECBase::ECString*)name + L".mmh"), a2, (int)a3, a4, a5, a6);
    }
    return result;
}

// From src/Rendering/0x00527760_Eclipse_IGraphicsInternal_SetSimplePixelShaders.cpp
// FUNCTION: 0x00527760
void Eclipse::IGraphicsInternal::SetSimplePixelShaders(bool value)
{
    Graphics::SetForceSimplePixelShader(value);
}

// From src/Rendering/0x00527770_Eclipse_IGraphicsInternal_SetFlag_0xC6.cpp
// FUNCTION: 0x00527770
void Eclipse::IGraphicsInternal::SetFlag_0xC6(bool value)
{
    f_c6 = value;
}

// From src/Rendering/0x00527780_Eclipse_IGraphicsInternal_SetFlag_0xC7.cpp
// FUNCTION: 0x00527780
void Eclipse::IGraphicsInternal::SetFlag_0xC7(bool value)
{
    f_c7 = value;
}

// From src/Rendering/0x00527790_Eclipse_IGraphicsInternal_SetString_0xD0.cpp
// FUNCTION: 0x00527790
ECBase::ECString& Eclipse::IGraphicsInternal::SetString_0xD0(const ECBase::ECString& value)
{
    return strD0 = value;
}

// From src/Rendering/0x005277A0_Eclipse_IGraphicsInternal_GetMoviePlayer.cpp
// FUNCTION: 0x005277A0
void* Eclipse::IGraphicsInternal::GetMoviePlayer()
{
    return ((Eclipse::GraphicsSubobject*)renderer)->GetMoviePlayerObject();
}

// From src/Rendering/0x005277B0_Eclipse_IGraphicsInternal_SetCurrentScene.cpp
// FUNCTION: 0x005277B0
void Eclipse::IGraphicsInternal::SetCurrentScene(Graphics::ISceneInstance* scene)
{
    scene58 = scene;
    ApplyLightQuality();
}

// From src/Rendering/0x005277D0_Eclipse_IGraphicsInternal_GetDisplayEnumerator.cpp
// FUNCTION: 0x005277D0
void* Eclipse::IGraphicsInternal::GetDisplayEnumerator()
{
    return D3DDriver::D3DGraphicsDriverManager::Get()->BuildExternalDeviceCaps();
}

// From src/Rendering/0x005277E0_Eclipse_IGraphicsInternal_DrawVignette.cpp
// FUNCTION: 0x005277E0
void Eclipse::IGraphicsInternal::DrawVignette()
{
    vignetteMaterial->DrawWith(vignetteMesh, Renderer::GetViewState(), 1);
}

// From src/Rendering/0x00527810_Eclipse_IGraphicsInternal_SetCutsceneRunning.cpp
// FUNCTION: 0x00527810
void Eclipse::IGraphicsInternal::SetCutsceneRunning()
{
    f_c9 = 1;
}

// From src/Rendering/0x00527820_Eclipse_IGraphicsInternal_ClearCutsceneRunning.cpp
// FUNCTION: 0x00527820
void Eclipse::IGraphicsInternal::ClearCutsceneRunning()
{
    f_c9 = 0;
}

// From src/Rendering/0x00527830_Eclipse_IGraphicsInternal_IsCutsceneRunning.cpp
// FUNCTION: 0x00527830
bool Eclipse::IGraphicsInternal::IsCutsceneRunning()
{
    return f_c9;
}

// From src/Rendering/0x00527840_Eclipse_IGraphicsInternal_WaitForRenderThread.cpp
// FUNCTION: 0x00527840
void Eclipse::IGraphicsInternal::WaitForRenderThread()
{
    if (unk118 != 0)
        unk118->DrainAndReset();
}

// From src/Rendering/0x00527850_Eclipse_IGraphicsInternal_SetLoadingScreenRendering.cpp
// FUNCTION: 0x00527850
void Eclipse::IGraphicsInternal::SetLoadingScreenRendering(bool on)
{
    static bool s_loadingScreenRenderingEnabled;
    if (s_loadingScreenRenderingEnabled && loadingScreenOn != on) {
        loadingScreenOn = on;
        if (!on && loadingTask != 0) {
            if (EclipseGame::Get() != 0) {
                if (EclipseGame::Get()->field25b == 0)
                    loadingTask->WaitUntilFinished();
            }
        }
    }
}

// FUNCTION: 0x00527AC0
void Eclipse::IGraphicsInternal::AddFrameBufferEffect(void* effect)
{
    // Slot 0x60 returns the renderer here; the shared interface leaves its return unspecified.
    typedef Renderer::Renderer* (__thiscall *GetRenderer)(IGraphics*);
    reinterpret_cast<GetRenderer>((*reinterpret_cast<void***>(this))[0x60 / sizeof(void*)])(this)->AddFrameBufferEffect(effect);
}

// FUNCTION: 0x00527AE0
void Eclipse::IGraphicsInternal::RemoveFrameBufferEffect(void* effect)
{
    GetRenderer()->RemoveFrameBufferEffect(effect);
}

// From src/Rendering/0x00527B00_Eclipse_IGraphicsInternal_RequestRendererReload.cpp
// FUNCTION: 0x00527B00
void Eclipse::IGraphicsInternal::RequestRendererReload()
{
    rendererReloadRequested = true;
}

// From src/Rendering/0x00527B10_Eclipse_IGraphicsInternal_EnableGameRendering.cpp
// FUNCTION: 0x00527B10
void Eclipse::IGraphicsInternal::EnableGameRendering()
{
    gameRenderingFlag = 1;
    g_gameRenderingEnabled = 1;
    TexManager::EnableAsyncLoading();
    TexManager::EnableTexturePool();
}

// From src/Rendering/0x00527E00_Eclipse_IGraphicsInternal_SetPlayerPosition.cpp
// FUNCTION: 0x00527E00
void Eclipse::IGraphicsInternal::SetPlayerPosition(const Math::Vector4f* position)
{
    scene58->SetPlayerPosition(position);
}

// From src/Rendering/0x00527E10_Eclipse_IGraphicsInternal_RenderScene.cpp
// FUNCTION: 0x00527E10
void Eclipse::IGraphicsInternal::RenderScene(Graphics::ISceneInstance* scene)
{
    static Graphics::ISceneInstance* volatile s_lastRenderedScene;
    Graphics::ISceneInstance* old = scene58;
    scene58 = scene;
    s_lastRenderedScene = scene;
    void* camera = scene->GetCamera();
    Renderer::Renderer* r = (Renderer::Renderer*)scene->offscreenTarget;

    if (camera != 0) {
        if (r != 0) {
            r->BeginRender(camera);
            r->Clear();
        }
        scene->DrawScene();
        scene->FinishDraw();
        if (r != 0)
            r->EndRender(camera);
    }
    scene->ClearDrawFlag();
    scene58 = old;
}

// From src/Rendering/0x00527E90_Eclipse_IGraphicsInternal_PresentRect.cpp
// FUNCTION: 0x00527E90
void Eclipse::IGraphicsInternal::PresentRect(void* a, void* b, void* c, void* d, void* e)
{
    ((Renderer::PresentTarget*)renderer)->Slot6(a, b, c, d, e);
}

// From src/Rendering/0x00527EA0_Eclipse_IGraphicsInternal_CreateDebugBox.cpp
// FUNCTION: 0x00527EA0
void* Eclipse::IGraphicsInternal::CreateDebugBox(void* min, void* max)
{
    return GraphicsStructures::CreateBoxPrimitive(min, max, 0, -1, 0, 0, 10.0f);
}

// From src/Rendering/0x00527ED0_Eclipse_IGraphicsInternal_CreateDebugMesh.cpp
// FUNCTION: 0x00527ED0
void* Eclipse::IGraphicsInternal::CreateDebugMesh(void* points)
{
    return GraphicsStructures::CreateTriangleMeshPrimitive(4, points, 0, 0);
}

// From src/Rendering/0x00528000_Eclipse_IGraphicsInternal_SetScreenshotSequence.cpp
// FUNCTION: 0x00528000
void Eclipse::IGraphicsInternal::SetScreenshotSequence(const ECBase::ECString& name)
{
    screenshotSequence = name;
    screenshotSequenceFrame = 0;
}

// From src/Rendering/0x00528030_Eclipse_IGraphicsInternal_SetWorldVisible.cpp
// FUNCTION: 0x00528030
void Eclipse::IGraphicsInternal::SetWorldVisible(bool visible)
{
    s_worldVisible = visible;
}

// From src/Rendering/0x00528040_Eclipse_IGraphicsInternal_SetShadowsEnabled.cpp
// FUNCTION: 0x00528040
void Eclipse::IGraphicsInternal::SetShadowsEnabled(bool enabled)
{
    Renderer::ShadowMaps::SetEnabled(enabled);
}

// From src/Rendering/0x00528050_Eclipse_IGraphicsInternal_SetFrameEffectsEnabled.cpp
// FUNCTION: 0x00528050
void Eclipse::IGraphicsInternal::SetFrameEffectsEnabled(bool enabled)
{
    g_frameEffectsEnabled = enabled;
}

// From src/Rendering/0x00528170_Eclipse_IGraphicsInternal_CreateModelNodeFromNames.cpp
// FUNCTION: 0x00528170
void* Eclipse::IGraphicsInternal::CreateModelNodeFromNames(void* names, void* a2, int a3, int a4, int a5)
{
    ECBase::ECDynArray<ECBase::ECString>* nameList = (ECBase::ECDynArray<ECBase::ECString>*)names;
    if (Stub::ReturnFalse()) {
        ECBase::ECString combined;
        for (unsigned int i = 0; i < nameList->size(); ++i) {
            combined = ((combined + L"[") + (*nameList)[i]) + L"] ";
        }
    }
    void* result;
    if (g_streamingThreadId != (unsigned int)-1 && Multithreading::GetCurrentThreadId() == g_streamingThreadId) {
        GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        result = mgr->CreateMergeObjectDirect(
            names, a2, Stub::ReturnMaxInt(), ECMemory::GetCurrentPoolId(), a3, a4, a5);
    } else {
        GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        result = mgr->CreateMergeObject(
            names, *(const ECBase::ECString*)a2, a3, a4, a5);
    }
    return result;
}

// From src/Rendering/0x00528450_Eclipse_IGraphicsInternal_ApplyLightQuality.cpp
// FUNCTION: 0x00528450
void Eclipse::IGraphicsInternal::ApplyLightQuality()
{
    unsigned i;
    if (scene58 != 0)
        ApplySceneLightQuality(scene58);
    for (i = 0; i < offscreenScenes.size(); i++) {
        Graphics::ISceneInstance*& p = offscreenScenes[i];
        if (p != 0) {
            ApplySceneLightQuality(offscreenScenes[i]);
        }
    }
}

// From src/Rendering/0x00528B00_Eclipse_IGraphicsInternal_DestroyRegisteredObjects.cpp
// FUNCTION: 0x00528B00
bool Eclipse::IGraphicsInternal::DestroyRegisteredObjects()
{
    Graphics::IBaseObject** it = ObjectBegin(objects);
    while (it != ObjectEnd(objects)) {
        scene58->RemoveObject(*it, false);
        delete *it;
        ++it;
    }
    return true;
}

// From src/Rendering/0x00528FA0_Eclipse_IGraphicsInternal_UnregisterObject.cpp
// FUNCTION: 0x00528FA0
void Eclipse::IGraphicsInternal::UnregisterObject(Graphics::IBaseObject* obj)
{
    objects.RemoveValue(obj);
}

// From src/Rendering/0x00528FB0_Eclipse_IGraphicsInternal_RemoveOffscreenScene.cpp
// FUNCTION: 0x00528FB0
void Eclipse::IGraphicsInternal::RemoveOffscreenScene(Graphics::ISceneInstance* scene)
{
    offscreenScenes.RemoveValue(scene);
}

// From src/Rendering/0x00529510_Eclipse_IGraphicsInternal_RegisterObject.cpp
// FUNCTION: 0x00529510
void Eclipse::IGraphicsInternal::RegisterObject(Graphics::IBaseObject* obj)
{
    objects.push_back(obj);
}

// From src/Rendering/0x00529520_Eclipse_IGraphicsInternal_AddOffscreenScene.cpp
// FUNCTION: 0x00529520
void Eclipse::IGraphicsInternal::AddOffscreenScene(Graphics::ISceneInstance* value)
{
    offscreenScenes.push_back(value);
}

// From src/Rendering/0x00529C00_Eclipse_IGraphicsInternal_DeferDelete.cpp
// FUNCTION: 0x00529C00
void Eclipse::IGraphicsInternal::DeferDelete(unsigned int obj)
{
    deferredDeletes.push_back(obj);
}

// From src/Rendering/0x00529C20_Eclipse_IGraphicsInternal_FlushDeferredDeletes.cpp
// FUNCTION: 0x00529C20
void Eclipse::IGraphicsInternal::FlushDeferredDeletes()
{
    deferredDeletes.DeleteAll(0);
}

// From src/Rendering/0x0052A090_Eclipse_IGraphicsInternal_TickScene.cpp
// FUNCTION: 0x0052A090
void Eclipse::IGraphicsInternal::TickScene(
    Graphics::ISceneInstance* scene, bool tickFaces, bool stepWorld, bool frameFirst)
{
    Graphics::ISceneInstance* saved = scene58;
    scene58 = scene;
    Graphics::ISceneInstance* s = scene;
    void* cfg = s->GetCamera();
    Graphics::MaterialPass::ResetFrameStat();
    GraphicsStructures::AdvanceFrameStamp();
    s->PrepareFrame();
    s->BeginAnimationUpdate((void*)((void**)cfg)[1]);
    s->WaitAnimationUpdate();
    if (tickFaces) {
        FacialAnimation::FacialAnimationManager::Get()->slot13(field48);
        FacialAnimation::FacialAnimationManager::Get()->slot14();
    }
    s->UpdateObjects();
    if (stepWorld) {
        s->UpdatePhysics();
    }
    if (frameFirst) {
        WaitForRenderThread();
        FlushDeferredDeletes();
        Graphics::MaterialPass::ResetParameterPool();
    }
    s->BeginEmitterUpdate((void*)((void**)cfg)[1]);
    s->WaitEmitterUpdate();
    scene58 = saved;
}

// From src/Rendering/0x0052A150_Eclipse_IGraphicsInternal_ResetDevice.cpp
// FUNCTION: 0x0052A150
void Eclipse::IGraphicsInternal::ResetDevice()
{
    WaitForRenderThread();
    int a = vf40();
    int b = GetFrequency();
    ((SceneDataSink*)renderThreadDriver)->Slot2(&a, &b, f_c4 == 0);
    if (fieldF0 != 0)
        fieldF0->LoadShaders();
    if (gameRenderingFlag) {
        BuildMixGuiQuad();
        BuildVignetteMesh();
    }
    IGameRenderOperation** begin;
    IGameRenderOperation** end;
    vecRange.GetRange(&begin, &end);
    IGameRenderOperation** it = begin;
    IGameRenderOperation** last = end;
    for (; it < last; ++it) {
        ((RenderableItem*)*it)->Draw();
    }
    f_cb = true;
    f_115 = true;
    Renderer::SelectDepthPath();
}

// From src/Rendering/0x0052A210_Eclipse_IGraphicsInternal_HandleDeviceEvents.cpp
// FUNCTION: 0x0052A210
void Eclipse::IGraphicsInternal::HandleDeviceEvents()
{
    if (rendererReloadRequested) {
        rendererReloadRequested = false;
        WaitForRenderThread();
        Renderer::Renderer* r = renderer;
        r->ResetDisplay();
        Renderer::ScaleformRenderer* s = fieldF0;
        if (s != 0)
            s->LoadShaders();
        r = renderer;
        f_c4 = r->IsFullScreen();
    } else {
        if (fieldED != true)
            goto after;
        Renderer::ScaleformRenderer* s = fieldF0;
        fieldED = false;
        if (s != 0)
            s->LoadShaders();
    }
    f_115 = true;
after:
    if (f_cb == false) {
        WaitForRenderThread();
        renderer->RecoverDevice();
        Renderer::ScaleformRenderer* s = fieldF0;
        if (s != 0)
            s->LoadShaders();
        if (gameRenderingFlag != 0) {
            BuildMixGuiQuad();
            BuildVignetteMesh();
        }
        IGameRenderOperation** range[2];
        vecRange.GetRange(&range[0], &range[1]);
        IGameRenderOperation** p = range[0];
        IGameRenderOperation** last = range[1];
        for (; p < last; ++p) {
            ((Renderer::EndFrameTask*)*p)->slot2();
        }
        f_cb = true;
        f_115 = true;
    }
}

// From src/Rendering/0x0052AC20_Eclipse_IGraphicsInternal_IGraphicsInternal.cpp
// FUNCTION: 0x0052AC20
Eclipse::IGraphicsInternal::IGraphicsInternal()
    : objects(0)
    , pillarboxOn(false)
    , mutex18(true, 0)
    , offscreenScenes(0)
    , str74(L"RenderComponent")
    , event90(0, 0)
    , screenshotSequence()
    , f_c9(0)
    , applicationTimePaused(0)
    , f_cb(true)
    , strD0()
    , fieldF0(0)
    , guiMovies(GuiMovieEntry())
    , objD(0)
    , objE(0)
    , vignetteMaterial(0)
    , vignetteMesh(0)
    , gameRenderingFlag(0)
    , f_115(false)
    , unk118(0)
    , vecRange(0)
    , screenshotName()
    , hideInterface(0)
    , field158(0)
    , vec15C(0)
    , loadingScreenOn(false)
    , loadingTask(0)
    , deferredDeletes(0)
{
    field50 = 0x400;
    field54 = 0x300;
    frameSeconds = 0.0f;
    overlay60 = 0;
    scene58 = 0;
    field48 = 0.0;
    renderer = 0;
    applicationTime = 0.0;
    directDriver = 0;
    threadedDriver = 0;
    renderThreadDriver = 0;
    submitDriver = 0;
    unk38 = 0;
    f_c4 = false;
    f_c5 = false;
    f_c6 = true;
    f_c7 = false;
    f_c8 = 0;
    rendererReloadRequested = false;
    fieldED = false;
    screenshotSequenceFrame = 0;
}

// From src/Rendering/0x0052AE10_Eclipse_IGraphicsInternal_SetApplicationTimePaused.cpp
// FUNCTION: 0x0052AE10
void Eclipse::IGraphicsInternal::SetApplicationTimePaused(bool paused)
{
    applicationTimePaused = paused;
}

// From src/Rendering/0x0052AE20_Eclipse_IGraphicsInternal_GetScaleformRenderer.cpp
// FUNCTION: 0x0052AE20
Renderer::ScaleformRenderer* Eclipse::IGraphicsInternal::GetScaleformRenderer()
{
    return fieldF0;
}

// From src/Rendering/0x0052AE30_Eclipse_IGraphicsInternal_GetFlag_0xCB.cpp
// FUNCTION: 0x0052AE30
bool Eclipse::IGraphicsInternal::GetFlag_0xCB()
{
    return f_cb;
}

// From src/Rendering/0x0052AE40_Eclipse_IGraphicsInternal_SetFlag_0xCB.cpp
// FUNCTION: 0x0052AE40
void Eclipse::IGraphicsInternal::SetFlag_0xCB(bool value)
{
    f_cb = value;
}

// From src/Rendering/0x0052AE50_Eclipse_IGraphicsInternal_IsGameRenderingEnabled.cpp
// FUNCTION: 0x0052AE50
bool Eclipse::IGraphicsInternal::IsGameRenderingEnabled()
{
    return gameRenderingFlag;
}

// From src/Rendering/0x0052AE60_Eclipse_IGraphicsInternal_GetCurrentScene.cpp
// FUNCTION: 0x0052AE60
Graphics::ISceneInstance* Eclipse::IGraphicsInternal::GetCurrentScene()
{
    return scene58;
}

// From src/Rendering/0x0052AE70_Eclipse_IGraphicsInternal_IsFullScreen.cpp
// FUNCTION: 0x0052AE70
bool Eclipse::IGraphicsInternal::IsFullScreen()
{
    return f_c4;
}

// From src/Rendering/0x0052AE80_Eclipse_IGraphicsInternal_AdvanceApplicationTime.cpp
// FUNCTION: 0x0052AE80
void Eclipse::IGraphicsInternal::AdvanceApplicationTime(float dt)
{
    frameSeconds = dt;
    if (applicationTimePaused == 0)
        applicationTime = applicationTime + dt;
}

// From src/Rendering/0x0052AEA0_Eclipse_IGraphicsInternal_SetSceneTime.cpp
// FUNCTION: 0x0052AEA0
void Eclipse::IGraphicsInternal::SetSceneTime(double time)
{
    field48 = time;
}

// From src/Rendering/0x0052AEB0_Eclipse_IGraphicsInternal_RemoveEndFrameTask.cpp
// FUNCTION: 0x0052AEB0
void Eclipse::IGraphicsInternal::RemoveEndFrameTask(IGameRenderOperation* task)
{
    vecRange.RemoveValue(task);
}

// From src/Rendering/0x0052AED0_Eclipse_IGraphicsInternal_AddEndFrameTask.cpp
// FUNCTION: 0x0052AED0
void Eclipse::IGraphicsInternal::AddEndFrameTask(IGameRenderOperation* task)
{
    vecRange.push_back(task);
}

// From src/Rendering/0x0052AEF0_Eclipse_IGraphicsInternal_IGraphicsInternal.cpp
// FUNCTION: 0x0052AEF0
Eclipse::IGraphicsInternal::~IGraphicsInternal()
{
    FlushDeferredDeletes();
}
