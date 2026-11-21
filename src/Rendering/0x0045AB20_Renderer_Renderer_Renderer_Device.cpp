namespace Renderer { class ShaderParameter; }
class RenderObject { public: virtual void slot0(); virtual int GetHeight(); virtual int GetWidth(); };
namespace Graphics { class GraphicsDriver { public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void RenderMovieFrame();
virtual void* GetSwapChain(int);
virtual void slot5();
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
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual RenderObject* CreateBackBufferRenderTarget(int, int);
}; }

void* operator_new(unsigned int size);

namespace Multithreading {
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    ~SynchSafePointer();
    int pad[2];
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    ~vector();
    int pad[4];
};
}

namespace GraphicsStructures {
class Font {
public:
    Font(void* device, int sizeA_, int sizeB_);
    int pad[(0x818) / 4];
};
}

namespace Console {
class Console {
public:
    static void* Get();
};
}

namespace Renderer {
struct ClearColor { float r,g,b,a; ClearColor() : r(0), g(0), b(0), a(1) {} };
class FrameBufferEffects {
public:
    FrameBufferEffects(unsigned int reserve);
    ~FrameBufferEffects();
    int pad[5];
};

class Renderer {
public:
    Renderer(void* device);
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

    int unk4;
    Graphics::GraphicsDriver* device;                // +8
    void* swapChain;                                // +0xC
    RenderObject* r10;                              // +0x10
    Multithreading::SynchSafePointer sync14;        // +0x14
    int unk1C;                                      // +0x1C
    Multithreading::SynchSafePointer sync20;        // +0x20
    int unk28;                                      // +0x28
    std::vector<Renderer::ShaderParameter> vec;     // +0x2C
    void* font;                                     // +0x3C
    unsigned char flag40;
    unsigned char flag41;
    unsigned char flag42;
    unsigned char flag43;
    unsigned char flag44;
    unsigned char flag45;
    unsigned char flag46;
    unsigned char pad47;
    int unk48;
    int pad4c;
    ClearColor clearColor;
    FrameBufferEffects frameEffects;                // +0x60
    void* savedFrameEffects;                        // +0x74
    void* moviePlayer78;                            // +0x78
    unsigned char flag7c;                           // +0x7C
};
}

namespace Renderer {
struct Guard {
    Guard() {}
    ~Guard() {}
    int pad;
};
}

// FUNCTION: 0x0045AB20
Renderer::Renderer::Renderer(void* dev)
    : unk4(0), device((Graphics::GraphicsDriver*)dev), sync14((void*)0), unk1C(0), sync20((void*)0), unk28(0), vec(0),
      font(0), flag40(1), flag41(0), flag42(1), flag43(1), flag44(0), flag45(0),
      frameEffects(3)
{
    moviePlayer78 = 0;
    flag7c = 1;
    unk48 = 6;

    r10 = device->CreateBackBufferRenderTarget(0, 0);
    swapChain = device->GetSwapChain(0);
    font = new GraphicsStructures::Font(device, r10->GetWidth(), r10->GetHeight());
    void* c = Console::Console::Get();
    ((void (__thiscall*)(void*, void*))(*(void***)c)[14])(c, font);
}



