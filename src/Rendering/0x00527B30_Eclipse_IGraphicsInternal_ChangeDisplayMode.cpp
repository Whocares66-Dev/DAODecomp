// Candidate for 0x00527B30 Eclipse::IGraphicsInternal::ChangeDisplayMode.

namespace Renderer {
class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual bool slot5(void* hwnd, int* width, int* height, bool windowed);
    static void __cdecl CreateMainRenderTarget(unsigned int size);
};
void __cdecl SelectDepthPath();
}

class GfxObj {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2(int a, int b, int c, int d);
};

class Stub {
public:
    GfxObj* GetDword_0xC0();
};

class ConsoleObj {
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
    virtual void slot9(int h);
};

namespace Console {
class Console {
public:
    static void* Get();
};
}

class SizeProvider {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6(void* out);
};

class MoviePlayer {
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
};

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void EnableGameRendering();
    virtual void StartRenderer();
    virtual bool ChangeDisplayMode(void* hwnd, int height, int width, bool fullscreen);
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

    void WaitForRenderThread();

    char pad0[0x4c];
    int field50;
    int field54;
    void* obj58;
    Renderer::Renderer* renderer;
    char pad1[0xb4 - 0x60];
    void* fieldB4;
    char pad2[0xc4 - 0xb8];
    bool f_c4;
    char pad3[0xed - 0xc5];
    bool fieldED;
};
}

extern bool g_fullscreen;

// FUNCTION: 0x00527B30
bool Eclipse::IGraphicsInternal::ChangeDisplayMode(void* hwnd, int height, int width, bool fullscreen)
{
    WaitForRenderThread();
    int curW = field50;
    int curH = field54;
    if (height == -1) {
        fullscreen = f_c4;
        height = curH;
        width = curW;
    }
    bool result = renderer->slot5(hwnd, &width, &height, !fullscreen);
    if (result == true) {
    GfxObj* g = ((Stub*)obj58)->GetDword_0xC0();
    g->slot2(0, 0, width, height);
    ((ConsoleObj*)Console::Console::Get())->slot9(height);
    Renderer::Renderer::CreateMainRenderTarget(3);
    MarkMixGuiMoviesDirty();
    g_fullscreen = fullscreen;
    f_c4 = fullscreen;
    SizeProvider* sp = (SizeProvider*)fieldB4;
    struct { int w; int h; int pad; } out;
    sp->slot6(&out);
    field50 = out.w;
    field54 = out.h;
    if (GetMoviePlayer() != 0)
        ((MoviePlayer*)GetMoviePlayer())->slot13();
    Renderer::SelectDepthPath();
    bool res2 = *(volatile bool*)&result;
    fieldED = res2;
    return res2;
    }
    SetWindowSize(curW, curH);
    field50 = curW;
    field54 = curH;
    fieldED = result;
    return result;
}
