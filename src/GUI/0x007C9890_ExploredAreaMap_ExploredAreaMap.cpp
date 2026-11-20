#include <intrin.h>
__forceinline void ZeroPosition(float* p) { p[0]=0.0f; p[1]=0.0f; p[2]=0.0f; }
class IGameRenderOperation;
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
    virtual void AddEndFrameTask(IGameRenderOperation* task);
    virtual void RemoveEndFrameTask(IGameRenderOperation* task);
    virtual void SetLoadingScreenRendering(bool on);
    virtual void vfF4();
    virtual bool IsGameRenderingEnabled();
    virtual void BeginPillarbox();
    virtual void EndPillarbox();
    virtual ~IGraphicsInternal();

};
}
extern Eclipse::IGraphicsInternal* g_graphics;
class ExploredAreaMap;
namespace GUI { class GUIMap; }
class IGameRenderOperation {
public:
    virtual ~IGameRenderOperation();
    virtual void Execute() = 0;
    virtual void Restore() = 0;
    bool pending;
    IGameRenderOperation() : pending(false) {}
};
class MinimapRenderOperation : public IGameRenderOperation {
public:
    virtual void Execute();
    virtual void Restore();
    char pad1[8];
    float unk10[3];
    int unk1C;
    GUI::GUIMap* guiMap;
    char pad2[0xc];
    MinimapRenderOperation() { ZeroPosition(unk10); guiMap=0; }
};
class MinimapRefreshOperation : public MinimapRenderOperation {
public:
    virtual void Execute();
    virtual void Restore();
    float brushScale;
    ExploredAreaMap* exploredMap;
    char pad1[8];
    MinimapRefreshOperation() : exploredMap(0) {}
};
class ExploredAreaMap {
public:
    float left, bottom, right, top;
    unsigned char* bits;
    int bitsSize, width, height; volatile int lastCellX; int lastCellY;
    MinimapRenderOperation* renderOperation;
    MinimapRefreshOperation* refreshOperation;
    ExploredAreaMap();
};
// FUNCTION: 0x007C9890
ExploredAreaMap::ExploredAreaMap() {
    left = 0.0f; _ReadWriteBarrier(); bottom = 0.0f; bits = 0; _ReadWriteBarrier(); right = 0.0f; bitsSize = 0; _ReadWriteBarrier(); top = 0.0f; width = 0; height = 0; lastCellX = 0; lastCellY = 0;
    renderOperation = new MinimapRenderOperation;
    refreshOperation = new MinimapRefreshOperation;
    g_graphics->AddEndFrameTask(refreshOperation);
    g_graphics->AddEndFrameTask(renderOperation);
}
