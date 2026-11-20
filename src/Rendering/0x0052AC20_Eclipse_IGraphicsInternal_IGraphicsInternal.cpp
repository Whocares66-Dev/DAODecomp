namespace std {
template<class T> class vector {
public:
    vector(int unused);
    ~vector();
    int pad[4];
};
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    char pad[0x20];
};
class Event {
public:
    Event(unsigned char manualReset, unsigned char initialState);
    ~Event();
    int pad;
};
}

namespace Renderer {
class Renderer;
}

class GuiMovieEntry {
public:
    GuiMovieEntry();
    GuiMovieEntry(const GuiMovieEntry&);
    char pad[0x14];
};

class DefaultSet {
public:
    DefaultSet(GuiMovieEntry e);
    ~DefaultSet();
    char pad[0x10];
};

namespace Eclipse {
class IGraphics { public:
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
    ~IGraphics();
};
class IGraphicsInternal : public IGraphics {
public:
    IGraphicsInternal();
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
    virtual void* CreateModelNode(void* name, void* a2, void* a3, int a4, int a5, int a6);
    virtual void CreateModelNodeFromNames();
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

    std::vector<unsigned int> vec4;
    bool pillarboxOn;
    char pad15[3];
    Multithreading::Mutex mutex18;
    int unk38;
    float frameSeconds;
    char applicationTimeRaw[8];
    char field48Raw[8];
    int field50;
    int field54;
    int field58;
    Renderer::Renderer* renderer;
    void* overlay60;
    std::vector<unsigned int> vec64;
    std::wstring str74;
    Multithreading::Event event90;
    std::wstring str94;
    int unkB0;
    int unkB4;
    int unkB8;
    void* objBC;
    int unkC0;
    bool f_c4;
    bool f_c5;
    bool f_c6;
    bool f_c7;
    unsigned char f_c8;
    unsigned char f_c9;
    unsigned char applicationTimePaused;
    bool f_cb;
    char padCC[4];
    std::wstring strD0;
    bool rendererReloadRequested;
    bool fieldED;
    char padEE[2];
    void* fieldF0;
    DefaultSet dsetF4;
    void* objD;
    void* objE;
    void* vignetteMaterial;
    void* vignetteMesh;
    unsigned char gameRenderingFlag;
    bool f_115;
    char pad116[2];
    int unk118;
    std::vector<unsigned int> vec11C;
    std::wstring str12C;
    char pad148[0xc];
    unsigned char hideInterface;
    char pad155[3];
    int unk158;
    std::vector<unsigned int> vec15C;
    bool loadingScreenOn;
    char pad16D[3];
    void* loadingTask;
    std::vector<unsigned int> vec174;
};
}

// FUNCTION: 0x0052AC20
Eclipse::IGraphicsInternal::IGraphicsInternal()
    : vec4(0), pillarboxOn(false), mutex18(true, 0), vec64(0), str74(L"RenderComponent"),
      event90(0, 0), str94(), f_c9(0), applicationTimePaused(0), f_cb(true), strD0(),
      fieldF0(0), dsetF4(GuiMovieEntry()), objD(0), objE(0), vignetteMaterial(0), vignetteMesh(0),
      gameRenderingFlag(0), f_115(false), unk118(0), vec11C(0), str12C(), hideInterface(0),
      unk158(0), vec15C(0), loadingScreenOn(false), loadingTask(0), vec174(0)
{
    field50 = 0x400;
    field54 = 0x300;
    frameSeconds = 0.0f;
    overlay60 = 0;
    field58 = 0;
    *(double*)field48Raw = 0.0;
    renderer = 0;
    *(double*)applicationTimeRaw = 0.0;
    unkB4 = 0;
    unkB8 = 0;
    objBC = 0;
    unkC0 = 0;
    unk38 = 0;
    f_c4 = false;
    f_c5 = false;
    f_c6 = true;
    f_c7 = false;
    f_c8 = 0;
    rendererReloadRequested = false;
    fieldED = false;
    unkB0 = 0;
}




