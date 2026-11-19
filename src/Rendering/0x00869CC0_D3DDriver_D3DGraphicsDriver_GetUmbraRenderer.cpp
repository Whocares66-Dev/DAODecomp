// Candidate for 0x00869CC0 D3DDriver::D3DGraphicsDriver::GetUmbraRenderer.

void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

namespace D3DDriver {

class D3DUmbraRenderer {
public:
    int pad0[0x70 / 4];
    D3DUmbraRenderer(void* device, void* driver);
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    void* device;                               // +0x100
    int pad1[(0x736c - 0x104) / 4];
    D3DUmbraRenderer* umbraRenderer;            // +0x736C
    D3DUmbraRenderer* GetUmbraRenderer();
};

}

// FUNCTION: 0x00869CC0
D3DDriver::D3DUmbraRenderer* D3DDriver::D3DGraphicsDriver::GetUmbraRenderer()
{
    if (umbraRenderer == 0) {
        umbraRenderer = new D3DUmbraRenderer(device, this);
    }
    return umbraRenderer;
}
