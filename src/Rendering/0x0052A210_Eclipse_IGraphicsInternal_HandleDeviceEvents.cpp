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


#include "Eclipse/IGraphicsInternal.h"
// The exe calls GetRange out of line for this element type (0x005D2480).
template<> void ECBase::ECDynArray<IGameRenderOperation*>::GetRange(IGameRenderOperation** *first, IGameRenderOperation** *last);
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
