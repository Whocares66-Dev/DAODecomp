struct IDirect3DDevice9;

struct IDirect3DDevice9Vtbl {
    void* slots[96];
    int (__stdcall* SetVertexShaderConstantI)(IDirect3DDevice9* self, unsigned int StartRegister, const void* pConstantData, unsigned int Vector4iCount); // slot 96
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

namespace D3DDriver {
class D3DStateCache {
public:
    IDirect3DDevice9* device;  // +0
    void SetVertexShaderConstantI(unsigned int start_register, const void* data, unsigned int count, int unused);
};
}

// FUNCTION: 0x0086E6C0
void D3DDriver::D3DStateCache::SetVertexShaderConstantI(unsigned int start_register, const void* data, unsigned int count, int unused) {
    device->lpVtbl->SetVertexShaderConstantI(device, start_register, data, count);
}
