namespace Renderer {
class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ResetDisplay();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void RecoverDevice();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual bool IsFullScreen();
};

class ScaleformRenderer {
public:
    bool LoadShaders();
};

class EndFrameTask {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
};
}

class Core {
public:
    void GetVectorRange(void* outBegin, void* outEnd);
};

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
    void BuildMixGuiQuad();
    void BuildVignetteMesh();
    void HandleDeviceEvents();
private:
    char pad0[0x5c];
    Renderer::Renderer* renderer;
    char pad1[0xc4 - 0x60];
    bool f_c4;
    char pad2[0xcb - 0xc5];
    bool f_cb;
    char pad3[0xec - 0xcc];
    bool rendererReloadRequested;
    bool fieldED;
    Renderer::ScaleformRenderer* fieldF0;
    char pad4[0x114 - 0xf4];
    unsigned char gameRenderingFlag;
    bool f_115;
};
}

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
        if (fieldED != true) goto after;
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
        void** range[2];
        ((Core*)((char*)this + 0x11c))->GetVectorRange(&range[0], &range[1]);
        void** p = range[0];
        void** last = range[1];
        for (; p < last; ++p) {
            ((Renderer::EndFrameTask*)*p)->slot2();
        }
        f_cb = true;
        f_115 = true;
    }
}
