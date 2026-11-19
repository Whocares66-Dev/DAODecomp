struct IDirect3DDevice9;

namespace D3DDriver {

class D3DRenderFX {
public:
    int pad0[2];  // 8 bytes
    D3DRenderFX(const void* data, IDirect3DDevice9* device, unsigned int size);
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;  // +0x100
    D3DRenderFX* CreateEffectFromMemory(const void* data, unsigned int size);
};
}

// FUNCTION: 0x00868B40
D3DDriver::D3DRenderFX* D3DDriver::D3DGraphicsDriver::CreateEffectFromMemory(const void* data, unsigned int size)
{
    if (device != 0) {
        return new D3DRenderFX(data, device, size);
    }
    return 0;
}
