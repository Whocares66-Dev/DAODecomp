#include <windows.h>

namespace Graphics {
class GraphicsDriver {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* CreateSwapChain(int a, int b, int c, int d, int e, int f);
    virtual void* CreateDefaultSwapChain(int a);
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void SetClearDepth(float d);
    virtual void SetClearStencil(int s);
};
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* p);
    ~SynchSafePointer();
    int pad[2];
};
class SynchSafePointerAny {
public:
    SynchSafePointerAny(void* p);
    ~SynchSafePointerAny();
    int pad[2];
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    ~vector();
    int pad[3];
};
}

namespace Graphics {
class MaterialObjectRef;
class MaterialObjectManager {
public:
    static MaterialObjectManager* Get();
    MaterialObjectRef* CreateInstance(void* name);
};
class MaterialObjectRef {
public:
    virtual void vfn0(int flags);
    void SelectSemantic(void* name);
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
};
}

namespace Renderer {

class FrameBufferEffects {
public:
    FrameBufferEffects(unsigned int reserve);
    ~FrameBufferEffects();
    int pad[5];
};

class MoviePlayerInternal {
public:
    int pad[0xa0 / 4];
    MoviePlayerInternal(void* renderer);
};

class ClearColor {
public:
    float v[4];
    __forceinline ClearColor() { v[0] = 0.0f; v[1] = 0.0f; v[2] = 0.0f; v[3] = 1.0f; }
};

class Renderer {
public:
    virtual void ApplyCamera(void* camera, void* viewState);
    virtual void slot1();
    virtual void slot2();
    virtual void RenderMovieFrame();
    virtual void ResetDisplay();
    virtual bool AttachWindow(void* hwnd, int* width, int* height, int flag);
    virtual void PresentSurfaceRect();
    virtual void PresentSurface();
    virtual void RecoverDevice();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void GetTargetTexture();
    virtual void slot13();
    virtual void IsFullScreen();
    virtual void CollectResourceFootprint();
    virtual ~Renderer() {}
    virtual void slot16(int a);
    Renderer(Graphics::GraphicsDriver* dev, int a2, int a3, int a4, unsigned char a5, unsigned char a6, unsigned char a7, unsigned char a8, int a9);
    int unk4;
    Graphics::GraphicsDriver* device;
    void* surface0C;
    void* r10;
    Multithreading::SynchSafePointer synch14;
    int unk1C;
    Multithreading::SynchSafePointerAny synch20;
    Graphics::MaterialObjectRef* field28;
    std::vector<int> vec2C;
    int pad38;
    int unk3C;
    unsigned char flag40;
    unsigned char flag41;
    unsigned char flag42;
    unsigned char flag43;
    unsigned char flag44;
    unsigned char flag45;
    unsigned char flag46;
    unsigned char pad47;
    int unk48;
    int unk4C;
    ClearColor clearColor;
    FrameBufferEffects frameEffects;
    void* savedFrameEffects;
    void* moviePlayer78;
    unsigned char flag7C;
};

}

namespace Renderer {
static const char* s_dummy_unused = 0;
}

// FUNCTION: 0x0045A7E0
Renderer::Renderer::Renderer(Graphics::GraphicsDriver* dev, int a2, int a3, int a4, unsigned char a5, unsigned char a6, unsigned char a7, unsigned char a8, int a9)
    : device(dev), synch14(0), synch20(0), field28(0), vec2C(0), flag45(a5), unk3C(0),
      flag41(1), flag44(1), flag46(a6), frameEffects(3), savedFrameEffects(0), moviePlayer78(0), flag7C(1)
{
    unk4 = (int)D3DDriver::D3DGraphicsDriverManager::Get();
    if (unk4 != 0 && device != 0) {
        if (flag46 == 1) {
            surface0C = device->CreateSwapChain(a2, a3, a4, 1, 1, a9);
        } else {
            surface0C = device->CreateDefaultSwapChain(a9);
        }
        unk48 = 1;
        if (a7 != 0) {
            unk48 = 3;
            device->SetClearDepth(1.0f);
        }
        if (a8 != 0) {
            unk48 |= 4;
            device->SetClearStencil(0x7f);
        }
        ((General::SafePointer*)&synch14)->Assign(0);
        r10 = 0;
        ((General::SafePointer*)&synch20)->Assign(0);
        unk1C = 0;
        flag40 = 1;
        if (device != 0 && a5 == 1) {
            Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
            if (field28 != 0) {
                field28->vfn0(1);
            }
            field28 = mgr->CreateInstance((void*)0xc1eb74);
            if (field28 != 0) {
                field28->SelectSemantic((void*)0xc1eb90);
            }
            moviePlayer78 = new MoviePlayerInternal(device);
        }
    }
}
