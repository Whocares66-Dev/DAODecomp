// Candidate for 0x00869980 D3DDriver::D3DGraphicsDriver::UnbindRenderTarget.

namespace D3DDriver {

struct D3DDevice {
    void** vtable;
};

class D3DGraphicsDriver {
public:
    char pad0[0x100];
    D3DDevice* device;
    void UnbindRenderTarget(unsigned int index);
};

}

typedef long (__stdcall* SetRenderTargetFn)(D3DDriver::D3DDevice*, unsigned int, void*);

// FUNCTION: 0x00869980
void D3DDriver::D3DGraphicsDriver::UnbindRenderTarget(unsigned int index)
{
    D3DDevice* dev = device;
    ((SetRenderTargetFn)dev->vtable[0x94 / 4])(dev, index, 0);
}
