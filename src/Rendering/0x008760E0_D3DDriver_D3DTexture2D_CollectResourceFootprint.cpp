#include "D3DDriver/D3DTexture2D.h"
#include "Graphics/MemoryFootprintTally.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x008760E0
void D3DDriver::D3DTexture2D::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    int bytes;
    int unused;
    GetMemoryFootprint(&unused, &bytes);
    tally->Add(reinterpret_cast<unsigned int>(deviceTexture), bytes);
}
