#pragma once
#include "Graphics/RenderFX.h"

#include <windows.h>

struct IDirect3DDevice9;
struct ID3DXEffect;

namespace D3DDriver
{
class D3DRenderFX : public Graphics::RenderFX
{
  public:
    virtual ~D3DRenderFX(); // slot 0, 0x00874080
    D3DRenderFX(const void *data, IDirect3DDevice9 *device, unsigned int size);
    ID3DXEffect *D3DRenderFX_data; // +0x4
};
} // namespace D3DDriver
