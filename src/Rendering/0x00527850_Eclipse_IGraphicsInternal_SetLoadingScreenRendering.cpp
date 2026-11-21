#include "Eclipse/UpdateAndRenderLoadingGUITask.h"  // verified class header (tools/adopt.py)
namespace Eclipse {

}

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x25b];
    unsigned char field25b;
};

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
    virtual void RenderFrame();
    virtual void EndFrame();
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

    char pad0[0x168];
    bool loadingScreenOn;
    char pad1[0x170 - 0x16D];
    Eclipse::UpdateAndRenderLoadingGUITask* loadingTask;
};
}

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
