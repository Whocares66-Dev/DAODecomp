#include <d3d9.h>
namespace D3DDriver {
class D3DStateCache {
public:
    IDirect3DDevice9* device;
    void SetPixelShaderConstantI(unsigned int start_register, const void* data, unsigned int count, int unused);
};
}
// FUNCTION: 0x0086E720
void D3DDriver::D3DStateCache::SetPixelShaderConstantI(unsigned int start_register, const void* data, unsigned int count, int unused) {
    device->SetPixelShaderConstantI(start_register, static_cast<const int*>(data), count);
}
