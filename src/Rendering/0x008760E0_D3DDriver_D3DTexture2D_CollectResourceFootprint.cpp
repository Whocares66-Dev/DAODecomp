#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Graphics/MemoryFootprintTally.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)
struct IDirect3DTexture9;

namespace D3DDriver {
class D3DTexture2D : public General::Token, public Graphics::IMemoryFootprint {
public:
    int pad0[0x11];  // deviceTexture is at +0x4C in the executable
    IDirect3DTexture9* deviceTexture;
    void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
};
}

// FUNCTION: 0x008760E0
void D3DDriver::D3DTexture2D::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    int bytes;
    int unused;
    reinterpret_cast<Graphics::IMemoryFootprint*>(reinterpret_cast<char*>(this) + 4)->GetMemoryFootprint(&unused, &bytes);
    tally->Add(reinterpret_cast<unsigned int>(deviceTexture), bytes);
}
