#include "Stub.h"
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

#include "Eclipse/IGraphicsInternal.h"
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
    GfxObj* g = ((GfxObj*)(((Stub*)scene58)->GetDword_0xC0()));
    g->slot2(0, 0, width, height);
    ((ConsoleObj*)Console::Console::Get())->slot9(height);
    Renderer::Renderer::CreateMainRenderTarget(3);
    MarkMixGuiMoviesDirty();
    g_fullscreen = fullscreen;
    f_c4 = fullscreen;
    SizeProvider* sp = (SizeProvider*)directDriver;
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
