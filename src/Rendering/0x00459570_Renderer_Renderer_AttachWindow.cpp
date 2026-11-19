#include <windows.h>

namespace Graphics {
class GraphicsDriver {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2(void* a, int b, int c);
    virtual void* s3(void* a, int b, int c, int d, int e, int f);
    virtual void* s4(int a);
};
class SubmitDriver {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5(void* swapChain);
};
void* GetSubmitDriver();
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    void ReloadTextures(bool all);
};
}

namespace Renderer {

class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual bool AttachWindow(void* hwnd, int* width, int* height, int flag);
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16(int a);
    int pad0;
    Graphics::GraphicsDriver* device;
    void* swapChain;
    int pad1[13];
    short pad2;
    unsigned char flag46;
};

}

// FUNCTION: 0x00459570
bool Renderer::Renderer::AttachWindow(void* hwnd, int* width, int* height, int flag)
{
    ((Graphics::SubmitDriver*)Graphics::GetSubmitDriver())->s5(swapChain);
    g_graphics->WaitForRenderThread();
    swapChain = 0;
    ShowWindow((HWND)hwnd, 1);
    if (flag46 == 0) {
        device->s2(width, (int)height, flag);
        TexManager::TextureManager::Get()->ReloadTextures(true);
    }
    if (flag46 == 1) {
        swapChain = device->s3(hwnd, *width, *height, 1, 1, 0);
    } else {
        swapChain = device->s4(0);
    }
    return true;
}
