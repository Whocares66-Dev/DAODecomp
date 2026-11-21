namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    void CopyFrom(const SynchSafePointer& p);
    __forceinline SynchSafePointer(const SynchSafePointer& p) { CopyFrom(p); }
    ~SynchSafePointer() {}
    int unk0;
    int unk4;
};
}

namespace Graphics { class GraphicsDriver; }
class RenderObject;

namespace Renderer {
class Renderer {
public:
    virtual void ApplyCamera(void* camera, void* viewState);
    virtual bool IsValid();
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
    virtual ~Renderer();
    int pad0;
    Graphics::GraphicsDriver* device;
    void* swapChain;
    RenderObject* r10;
    int pad1[12];
    unsigned char pad2;
    unsigned char flag45;
    short pad3;
    int pad4[11];
    void* savedFrameEffects;
    int pad5[2];
    Renderer(Graphics::GraphicsDriver* device, Multithreading::SynchSafePointer<void> sp);
    static Renderer* __cdecl CreateForTexture(Graphics::GraphicsDriver* device, const Multithreading::SynchSafePointer<void>& smartPtr);
};
}

// FUNCTION: 0x0045AE70
Renderer::Renderer* __cdecl Renderer::Renderer::CreateForTexture(Graphics::GraphicsDriver* device, const Multithreading::SynchSafePointer<void>& smartPtr)
{
    ::Renderer::Renderer* r = new ::Renderer::Renderer(device, smartPtr);
    if (!r->IsValid()) {
        delete r;
        return 0;
    }
    return r;
}
