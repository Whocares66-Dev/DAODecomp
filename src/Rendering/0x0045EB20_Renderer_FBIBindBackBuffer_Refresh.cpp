// Candidate for 0x0045EB20 Renderer::FBIBindBackBuffer::Refresh.

namespace Renderer {
namespace FrameBufferEffects {
extern float s_viewportScaleX;
extern float s_viewportScaleY;
extern int s_mainWidth;
extern int s_mainHeight;
}

class RenderTargetOuter {
public:
    virtual void Slot0();
    virtual unsigned int Slot1();
    virtual unsigned int Slot2();
};

class ViewDevice {
public:
    virtual void Slot0();
    virtual void Slot1(int a, int b, unsigned int c, unsigned int d, float e, float f);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual float Slot7();
    virtual float Slot8();
};

class FBIBindBackBuffer {
public:
    int pad0[4];
    ViewDevice* field_0x10;
    void Refresh();
};
}

extern Renderer::RenderTargetOuter* g_mainRenderTarget;

// FUNCTION: 0x0045EB20
void Renderer::FBIBindBackBuffer::Refresh()
{
    if (field_0x10 != 0) {
        float sy = FrameBufferEffects::s_viewportScaleY;
        unsigned int h = g_mainRenderTarget->Slot2();
        float sx = FrameBufferEffects::s_viewportScaleX;
        unsigned int w = g_mainRenderTarget->Slot1();
        int mh = FrameBufferEffects::s_mainHeight;
        int mw = FrameBufferEffects::s_mainWidth;
        field_0x10->Slot1(
            mw,
            mh,
            (unsigned int)((float)w * sx),
            (unsigned int)((float)h * sy),
            field_0x10->Slot7(),
            field_0x10->Slot8());
    }
}
