namespace Graphics {
class Driver {
public:
    virtual void slot0();  virtual void slot1();  virtual void slot2();  virtual void slot3();
    virtual void slot4();  virtual void slot5();  virtual void slot6();  virtual void slot7();
    virtual void slot8();  virtual void slot9();  virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39(int a, int b);
    virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
    virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
    virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
    virtual void* slot52(int a, unsigned int b);
    virtual void slot53();
    virtual void slot54(void* target);
};
void* __cdecl GetSubmitDriver();
}

class RenderTarget {
public:
    virtual void slot0();
    virtual int slot1();
    virtual int slot2();
    int unk4;
    float unk8;
    float unkC;
};

namespace Renderer {
class FrameBufferEffects {
public:
    static Graphics::Driver* s_driver;
    static int s_mainWidth;
    static int s_mainHeight;
    static void __cdecl OnResize(int width, int height, int targetWidth, int targetHeight, unsigned char force);
};
void __cdecl ReleaseRenderTargets(unsigned char release);
}

extern RenderTarget* g_mainRenderTarget;

namespace Renderer {
class Renderer {
public:
    static void __cdecl CreateMainRenderTarget(unsigned int size);
};
}

// FUNCTION: 0x004569F0
void __cdecl Renderer::Renderer::CreateMainRenderTarget(unsigned int size)
{
    ((Graphics::Driver*)Graphics::GetSubmitDriver())->slot54(g_mainRenderTarget);
    RenderTarget* t = (RenderTarget*)FrameBufferEffects::s_driver->slot52(0, (size << 16) | 2);
    g_mainRenderTarget = t;
    if (t != 0) {
        t->unk8 = 1.0f;
        ((RenderTarget* volatile&)g_mainRenderTarget)->unkC = 1.0f;
        ReleaseRenderTargets(0);
        FrameBufferEffects::OnResize(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight,
            g_mainRenderTarget->slot1(), g_mainRenderTarget->slot2(), 1);
    }
}
