namespace Graphics {
class GraphicsDriver {
public:
    virtual void vfn0();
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
    virtual void vfn11(int value);
    virtual void vfn12(float a, float b, float c, float d);
};
void* __cdecl GetCurrentDriver();
}

namespace Renderer {
class Renderer {
public:
    int pad0[0x48 / 4];
    unsigned int unk48;
    int pad1[(0x50 - 0x4C) / 4];
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    void Clear();
};
}

// FUNCTION: 0x004598A0
void Renderer::Renderer::Clear()
{
    if (unk48 != 0) {
        Graphics::GraphicsDriver* drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
        drv->vfn12(unk50, unk54, unk58, unk5C);
        drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
        drv->vfn11(unk48);
    }
}
