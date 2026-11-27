#include "D3DDriver/D3DRenderFX.h"

extern "C" long __stdcall D3DXCreateEffect(IDirect3DDevice9 *device,
                                           const void *data, unsigned int size,
                                           const void *defines, void *include,
                                           unsigned long flags, void *pool,
                                           void **effect, void **errors);

// From src/Rendering/0x00873FE0_D3DDriver_D3DRenderFX_D3DRenderFX.cpp
// FUNCTION: 0x00873FE0
D3DDriver::D3DRenderFX::D3DRenderFX(const void *data, IDirect3DDevice9 *device,
                                    unsigned int size) {
  D3DXCreateEffect(device, data, size, 0, 0, 0, 0, &this->D3DRenderFX_data, 0);
}

// From src/Rendering/0x00874020_D3DDriver_D3DRenderFX_D3DRenderFX.cpp
// FUNCTION: 0x00874020
D3DDriver::D3DRenderFX::~D3DRenderFX() {
  void *effect = this->D3DRenderFX_data;
  ((void(__stdcall *)(void *))(*(void ***)effect)[2])(effect);
}
