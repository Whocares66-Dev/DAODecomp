// The original translation unit of the object 0x00873FB0..0x008740A0 (tools/tu_map.py), functions in exe order.

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "Graphics/RenderFX.h"
#include "D3DDriver/D3DRenderFX.h"
#include <d3d9.h>
#include <d3dx9effect.h>

// From src/Rendering/0x00873FB0_Graphics_RenderFX_RenderFX.cpp
// FUNCTION: 0x00873FB0 Graphics::RenderFX::~RenderFX

// From src/Rendering/0x00873FE0_D3DDriver_D3DRenderFX_D3DRenderFX.cpp
// FUNCTION: 0x00873FE0
D3DDriver::D3DRenderFX::D3DRenderFX(const void *data, IDirect3DDevice9 *device, unsigned int size)
{
    D3DXCreateEffect(device, data, size, 0, 0, 0, 0, &this->D3DRenderFX_data, 0);
}

// From src/Rendering/0x00874020_D3DDriver_D3DRenderFX_D3DRenderFX.cpp
// FUNCTION: 0x00874020
D3DDriver::D3DRenderFX::~D3DRenderFX()
{
    this->D3DRenderFX_data->Release();
}
