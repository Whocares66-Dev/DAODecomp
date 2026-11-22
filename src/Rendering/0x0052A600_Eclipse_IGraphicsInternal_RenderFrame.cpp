// Candidate for 0x0052A600 Eclipse::IGraphicsInternal::RenderFrame.

// Supply the omitted constructor declarations while retaining the header layout.
#pragma push_macro("GetStageCount")
#define GetStageCount() GetStageCount(); Task(int kind) __pragma(pop_macro("GetStageCount"))
// These two slots are inherited in the executable, rather than overridden.
#define virtual
#pragma push_macro("virtual")
#undef virtual
#define RunInline HeaderRunInline
#pragma push_macro("RunInline")
#undef RunInline
#define RemoveFromQueue HeaderRemoveFromQueue
#pragma push_macro("RemoveFromQueue")
#undef RemoveFromQueue
#pragma push_macro("Eclipse")
#define Eclipse Eclipse {} __pragma(pop_macro("Eclipse")) __pragma(pop_macro("virtual")) __pragma(pop_macro("RunInline")) __pragma(pop_macro("RemoveFromQueue")) namespace Eclipse
#define unk18 unk18; UpdateAndRenderLoadingGUITask() : Multithreading::Task(2) { unk18 = false; }
#include "Eclipse/UpdateAndRenderLoadingGUITask.h"
#undef unk18
#undef virtual
#undef RunInline
#undef RemoveFromQueue

// Keep the loading-task header's Task in the manager's queue signatures.
#pragma push_macro("Task")
#define Task ThreadManagerHeaderTask
#pragma push_macro("TaskPriorityMap")
#define TaskPriorityMap TaskPriorityMap; __pragma(pop_macro("Task")) __pragma(pop_macro("TaskPriorityMap")) class TaskPriorityMap
#include "Multithreading/ThreadManager.h"

namespace Renderer {
class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void RenderMovieFrame();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void PresentSurface();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void* slot13();
};
void __cdecl BindMainRenderTarget(unsigned char flag);
}

class SlotObject {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual bool slot8();
};

class ObjBCStandIn {
public:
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
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
};

namespace Graphics {
void __cdecl SelectRenderThreadDriver(bool threaded);
}

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void EnableGameRendering();
    virtual void StartRenderer();
    virtual void ChangeDisplayMode();
    virtual void StopRenderer();
    virtual void DestroyRegisteredObjects();
    virtual void ApplyLightQuality();
    virtual void AddFrameBufferEffect(void* effect);
    virtual void RemoveFrameBufferEffect(void* effect);
    virtual void SetCurrentScene(void* scene);
    virtual void* GetCurrentScene();
    virtual void SetPlayerPosition();
    virtual void* CreateSceneCamera(void* name);
    virtual void vf30();
    virtual void* CreateScene();
    virtual void DestroyScene(void* scene);
    virtual int GetFrequency();
    virtual void vf40();
    virtual void SetWindowSize(int width, int height);
    virtual bool IsFullScreen();
    virtual void RequestRendererReload();
    virtual void UpdateFrame();
    virtual void RenderFrame(bool present);
    virtual void EndFrame(bool present);
    virtual void PresentRect();
    virtual void vf60();
    virtual void AdvanceApplicationTime(float dt);
    virtual void SetSceneTime(double time);
    virtual void SetApplicationTimePaused(bool paused);
    virtual void RegisterObject();
    virtual void UnregisterObject();
    virtual void CreateDebugBox();
    virtual void CreateDebugMesh();
    virtual void CreateModelNode();
    virtual void CreateModelNodeFromNames();
    virtual void* CreateModelNode(void* name, void* a2, void* a3, int a4, int a5, int a6);
    virtual void RequestScreenshot();
    virtual void SaveScreenshots();
    virtual void SetScreenshotSequence();
    virtual void SetWorldVisible();
    virtual void SetShadowsEnabled();
    virtual void SetFlag_BF7B74(bool value);
    virtual void SetSimplePixelShaders(bool value);
    virtual void SetFrameEffectsEnabled();
    virtual void SetFlag_0xC6(bool value);
    virtual void SetFlag_0xC7(bool value);
    virtual void SetIgnoreVoicePosition(unsigned char flag);
    virtual void* SetString_0xD0(void* value);
    virtual void* GetDisplayEnumerator();
    virtual void* GetMoviePlayer();
    virtual void ForwardToRenderers();
    virtual void* GetScaleformRenderer();
    virtual void AddGuiMovie(void* view, int layer, int rect);
    virtual void RemoveGuiMovie();
    virtual void MarkMixGuiMoviesDirty();
    virtual bool GetFlag_0xCB();
    virtual void SetFlag_0xCB(bool value);
    virtual void ResetDevice();
    virtual void SetClearColor(float* rgba);
    virtual void AddEndFrameTask(void* task);
    virtual void RemoveEndFrameTask(void* task);
    virtual void SetLoadingScreenRendering(bool on);
    virtual void vfF4();
    virtual bool IsGameRenderingEnabled();
    virtual void BeginPillarbox();
    virtual void EndPillarbox();
    virtual ~IGraphicsInternal();

    char pad0[0x58];
    Renderer::Renderer* renderer;
    char pad1[0x5c];
    ObjBCStandIn* objBC;
    char pad2[0xac];
    bool loadingScreenOn;
    char pad3[3];
    Eclipse::UpdateAndRenderLoadingGUITask* loadingTask;

    void WaitForRenderThread();
    void HandleDeviceEvents();
    void DisplayMovies();
    bool DrawGuiMovies();
    void DrawOverlaySceneAndConsole();
};
}

// FUNCTION: 0x0052A600
void Eclipse::IGraphicsInternal::RenderFrame(bool present)
{
    if (loadingScreenOn)
    {
        if (loadingTask == 0)
        {
            WaitForRenderThread();
            loadingTask = new UpdateAndRenderLoadingGUITask();
            reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->QueueTask(loadingTask, 0);
        }
        return;
    }
    if (loadingTask != 0)
    {
        reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->RemoveTask(loadingTask);
        delete loadingTask;
        loadingTask = 0;
    }
    Graphics::SelectRenderThreadDriver(false);
    HandleDeviceEvents();
    if (renderer->slot13() != 0 && ((SlotObject*)renderer->slot13())->slot8())
    {
        WaitForRenderThread();
        objBC->slot18();
        DisplayMovies();
        renderer->RenderMovieFrame();
        Graphics::SelectRenderThreadDriver(true);
        Renderer::BindMainRenderTarget(0);
        DrawGuiMovies();
        DrawOverlaySceneAndConsole();
        objBC->slot19();
        SaveScreenshots();
        if (present)
            renderer->PresentSurface();
    }
    else
    {
        EndFrame(present);
    }
    Graphics::SelectRenderThreadDriver(false);
}
