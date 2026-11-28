#pragma once
#include "Graphics/RenderFX.h"

inline Graphics::RenderFX::~RenderFX()
{
}

#include <windows.h>

struct IDirect3DDevice9;

namespace D3DDriver
{
class D3DRenderFX : public Graphics::RenderFX
{
  public:
    virtual ~D3DRenderFX(); // slot 0, 0x00874080
    D3DRenderFX(const void *data, IDirect3DDevice9 *device, unsigned int size);
    void *D3DRenderFX_data; // +0x4 own, 2 files; also: void* effect (structs.csv,
                            // 1 files)
};
} // namespace D3DDriver
