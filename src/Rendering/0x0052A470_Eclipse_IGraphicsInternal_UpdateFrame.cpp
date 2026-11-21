
// best attempt, score 89 (0 = match), GPT-6.1 Terra (Codex): Best score 89, 374 versus 398 bytes; first difference branch displacement at +0x116, loop body +0x123 to +0x13f lacks repeated checked-array bounds test, tail +0x154 and +0x16f uses different registers. Reading g_clientExoApp separately for worldTimer matched all instructions through +0x115; SceneCount condition corrected comparison direction. Tried loop comparison forms, pointer fields, signed index and bounds, declaration order, inline array access, and volatile member reads: optimizer folds repeated check or adds extra loads, best alternative score 94. Suspect original checked ECDynArray operator uses a source shape that inhibits optimizer elimination without volatile.
// Candidate for 0x0052A470 Eclipse::IGraphicsInternal::UpdateFrame.

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    char pad0[0x14];
};
}

namespace Eclipse {
class UpdateAndRenderLoadingGUITask : public Multithreading::Task {
public:
    UpdateAndRenderLoadingGUITask() : Multithreading::Task(2) { flag18 = false; }
    virtual ~UpdateAndRenderLoadingGUITask();
    bool flag18;
    void WaitUntilFinished();
};
}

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

class TimeSource {
public:
    virtual void slot0();
    virtual void slot1();
    virtual float slot2();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0xb8];
    TimeSource* timeSource;
};

class WorldTimer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual float GetDeltaSeconds();
};

class CClientExoApp {
public:
    char pad0[0xd4];
    WorldTimer* worldTimer;
    void UpdateGUI(float delta, float time);
};
extern CClientExoApp* g_clientExoApp;

namespace Graphics {
class ISceneInstance {
public:
    char pad0[0x11];
    bool drawOnce;
    bool IsPhysicsSimulationEnabled();
    void SetPhysicsSimulationEnabled(bool enable);
    void UpdatePhysics();
    bool IsActive();
};

class MaterialPass {
public:
    static void __cdecl ResetParameterPool();
};
}

namespace GraphicsStructures {
void __cdecl ResetParticleVertexPools();
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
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
    virtual void UpdateFrame(bool stepWorld);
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

    char pad0[0x54];
    Graphics::ISceneInstance* scene58;
    Renderer::Renderer* renderer;
    int unk60;
    ECBase::ECDynArray<Graphics::ISceneInstance*> offscreenScenes;
    char pad2[0xa1];
    bool f_115;
    char pad3[0x56];
    bool loadingScreenOn;
    char pad4[3];
    Eclipse::UpdateAndRenderLoadingGUITask* loadingTask;

    void WaitForRenderThread();
    void TickScene(void* scene, bool tickFaces, bool stepWorld, bool frameFirst);
};
}

// FUNCTION: 0x0052A470
void Eclipse::IGraphicsInternal::UpdateFrame(bool stepWorld)
{
    if (g_clientExoApp != 0 && !loadingScreenOn)
    {
        if (loadingTask != 0)
            loadingTask->WaitUntilFinished();
        float dt;
        EclipseGame* game = EclipseGame::Get();
        float a = game->timeSource->slot2();
        if (a > (double)0.1f)
            dt = 0.1f;
        else
        {
            game = EclipseGame::Get();
            dt = game->timeSource->slot2();
        }
        CClientExoApp* app = g_clientExoApp;
        WorldTimer* wt = g_clientExoApp->worldTimer;
        app->UpdateGUI(dt, wt->GetDeltaSeconds());
    }
    if (renderer->slot13() != 0 && ((SlotObject*)renderer->slot13())->slot8())
    {
        if (stepWorld)
        {
            bool p = scene58->IsPhysicsSimulationEnabled();
            scene58->SetPhysicsSimulationEnabled(false);
            scene58->UpdatePhysics();
            scene58->SetPhysicsSimulationEnabled(p);
        }
        WaitForRenderThread();
        Graphics::MaterialPass::ResetParameterPool();
        return;
    }
    GraphicsStructures::ResetParticleVertexPools();
    int iVar5;
    bool bVar3 = f_115;
    bool bStack_4 = true;
    unsigned uVar8;
    for (uVar8 = 0; uVar8 < offscreenScenes.size(); uVar8 = uVar8 + 1)
    {
        Graphics::ISceneInstance* this_02 = offscreenScenes[uVar8];
        if (bVar3 != false)
            this_02->drawOnce = true;
        if (this_02->IsActive())
        {
            TickScene(this_02, false, false, bStack_4);
            bStack_4 = false;
        }
    }
    TickScene(scene58, true, stepWorld, bStack_4);
}





