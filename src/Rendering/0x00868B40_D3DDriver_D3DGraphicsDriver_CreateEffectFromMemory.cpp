#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DRenderFX.h"  // verified class header (tools/adopt.py)
struct IDirect3DDevice9;

namespace D3DDriver {

}

// FUNCTION: 0x00868B40
Graphics::RenderFX* D3DDriver::D3DGraphicsDriver::CreateEffectFromMemory(const void* data, unsigned int size)
{
    if (device != 0) {
        return new D3DRenderFX(data, device, size);
    }
    return 0;
}
