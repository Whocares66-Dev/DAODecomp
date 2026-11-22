#include <windows.h>
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

extern int g_lastAppliedMaterialPass;

namespace Renderer {
void* GetViewState();
}

class Renderable {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(void* v);
};

class Overlay {
public:
    virtual void s0(void* a, void* b);
};

class Ctx {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual Graphics::ISceneInstance* s22();
    virtual void s23();
    virtual void s24();
    virtual Renderable* s25(int x);
};

class Stub {
public:
    Ctx* GetDword_0xC0();
};

namespace Console {
class Console {
public:
    void Update();
    static void* Get();
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0x58];
    void* unk58;
    char pad1[4];
    Overlay* overlay60;

    void DrawOverlaySceneAndConsole();
};
}

// FUNCTION: 0x00527320
void Eclipse::IGraphicsInternal::DrawOverlaySceneAndConsole()
{
    g_lastAppliedMaterialPass = 0;
    Ctx* ctx = ((Stub*)unk58)->GetDword_0xC0();
    Graphics::ISceneInstance* scene = ctx->s22();
    if (scene != 0) {
        Graphics::ICamera* view = (Graphics::ICamera*)((Stub*)scene)->GetDword_0xC0();
        if (scene->SubmitOverlayRenderables(view)) {
            overlay60->s0(view, Renderer::GetViewState());
            Ctx* ctx2 = ((Stub*)scene)->GetDword_0xC0();
            Renderable* r = ctx2->s25(0);
            void** slot = (*(void***)r) + 4;
            void* v = Renderer::GetViewState();
            (*(void (__thiscall**)(void*, void*))slot)(r, v);
        }
    }
    Console::Console* console = (Console::Console*)Console::Console::Get();
    console->Update();
}
