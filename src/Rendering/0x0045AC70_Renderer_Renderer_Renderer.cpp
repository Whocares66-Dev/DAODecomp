#include <windows.h>
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)

namespace Graphics {
class GraphicsDriver {
public:
    int pad[1];
};
}

namespace Renderer { class ShaderParameter; }
namespace std {
template<> vector<Renderer::ShaderParameter>::~vector();
}
namespace Multithreading {
template<> SynchSafePointer<int>::~SynchSafePointer();
}

class RenderObject {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
};

namespace Multithreading {
class SynchSafePointerAny {
public:
    ~SynchSafePointerAny();
    void Release();
    void* Assign(void* target);
    int pad[2];
};
}

namespace Renderer {

class ShaderParameter;

class MoviePlayerInternal {
public:
    virtual void vfn0(int flags);
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14(int flags);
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
    virtual ~Renderer();
    virtual void slot16(int a);
    int pad0;
    Graphics::GraphicsDriver* device;
    void* surface0C;
    RenderObject* r10;
    Multithreading::SynchSafePointer<int> synch14;
    int pad18;
    int unk1C;
    Multithreading::SynchSafePointerAny synch20;
    void* field28;
    std::vector<ShaderParameter> vec2C;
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

// FUNCTION: 0x0045AC70
Renderer::Renderer::~Renderer()
{
    if (moviePlayer78 != 0) {
        static_cast<MoviePlayerInternal*>(moviePlayer78)->vfn14(1);
        moviePlayer78 = 0;
    }
    if (field28 != 0) {
        static_cast<MoviePlayerInternal*>(field28)->vfn0(1);
    }
    field28 = 0;
    if (surface0C != 0) {
        void* drv = Graphics::GetSubmitDriver();
        void** vt = *(void***)drv;
        ((void (__thiscall*)(void*, void*))vt[0x14 / 4])(drv, surface0C);
    }
    {
        void* drv = Graphics::GetSubmitDriver();
        void** vt = *(void***)drv;
        ((void (__thiscall*)(void*, void*))vt[0xd8 / 4])(drv, r10);
    }
    {
        void* drv = Graphics::GetSubmitDriver();
        void** vt = *(void***)drv;
        ((void (__thiscall*)(void*, int))vt[0xd8 / 4])(drv, unk1C);
    }
    r10 = 0;
    reinterpret_cast<General::SafePointer*>(&synch14)->Assign(0);
    unk1C = 0;
    synch20.Assign(0);
    if (unk3C != 0) {
        static_cast<MoviePlayerInternal*>((void*)unk3C)->vfn0(1);
    }
    device = 0;
}
