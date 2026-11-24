#include <windows.h>
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)

namespace Graphics {
class GraphicsDriver {
public:
    int pad[1];
};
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
template<> class SynchSafePointer<void> {
public:
    SynchSafePointer(void* p);
    ~SynchSafePointer();
    void Release();
    void* GetDword_0x0(int a, int b);
    int pad[2];
};
class SynchSafePointerAny {
public:
    SynchSafePointerAny(void* p);
    ~SynchSafePointerAny();
    void Release();
    int pad[2];
};
}

namespace Multithreading {
class SynchSafePointerRef {
public:
    ~SynchSafePointerRef();
    void Release();
    int pad[1];
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

namespace Renderer {

class ShaderParameter;
}
// the element vector's count constructor and _Tidy are out of line, as the exe calls them
template<> std::vector<Renderer::ShaderParameter>::vector(size_type);
template<> __declspec(nothrow) void std::vector<Renderer::ShaderParameter>::_Tidy();
namespace Renderer {

__forceinline unsigned InitializeClearColor(ClearColor* color) {
    color->r = 0.0f;
    color->g = 0.0f;
    color->b = 0.0f;
    color->a = 1.0f;
    return 3;
}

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
    Renderer(Graphics::GraphicsDriver* dev, Multithreading::SynchSafePointerRef arg2, int arg3);
    int pad0;
    Graphics::GraphicsDriver* device;
    void* surface0C;
    RenderObject* r10;
    Multithreading::SynchSafePointer<void> synch14;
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

// FUNCTION: 0x0045A9F0
Renderer::Renderer::Renderer(Graphics::GraphicsDriver* dev, Multithreading::SynchSafePointerRef arg2, int arg3)
    : pad0(0), device(dev), surface0C(0), r10(0), synch14(&arg2), unk1C(0), synch20(0), field28(0),
      vec2C(0), unk3C(0), flag40(0), flag41(1), flag42(0), flag43(0), flag44(1), flag45(0), flag46(0),
      unk48(3), unk4C(0), frameEffects(InitializeClearColor(&clearColor)), moviePlayer78(0), flag7C(1)
{
    void** vt = *(void***)device;
    SmartData::Attribute* attr = (SmartData::Attribute*)synch14.GetDword_0x0(2, 0x1c);
    void* tex = attr->Get();
    r10 = (RenderObject*)((void* (__thiscall*)(void*, void*))vt[0xd4 / 4])(device, tex);
    ((void (__thiscall*)(void*, float))(*(void***)device)[0x34 / 4])(device, 1.0f);
    flag40 = 1;
}
