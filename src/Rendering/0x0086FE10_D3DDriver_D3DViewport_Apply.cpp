namespace Graphics {
class IViewport {
public:
    virtual ~IViewport() {}
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static void* Get();
};

class D3DViewport : public Graphics::IViewport {
public:
    virtual void Set();
    virtual void Apply();
    virtual void vf0C();
    virtual void vf10();
    virtual void Get();
    virtual void vf18();
    virtual float GetY();
    virtual float GetMax();
    virtual ~D3DViewport();

    D3DViewport();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
};
}

struct D3DWrappedDriver {
    int pad0[64];
    void* device;
};

typedef void* (__thiscall *VoidGetFn)(void*);
typedef long (__stdcall *SetViewportFn)(void*, const void*);

// FUNCTION: 0x0086FE10
void D3DDriver::D3DViewport::Apply()
{
    void* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    void* drv = ((VoidGetFn)(*(void***)mgr)[7])(mgr);
    D3DWrappedDriver* w = (D3DWrappedDriver*)((VoidGetFn)(*(void***)drv)[63])(drv);
    void* dev = w->device;
    void** vt = *(void***)dev;
    ((SetViewportFn)vt[47])(dev, &unk4);
}
