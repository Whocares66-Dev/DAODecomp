#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {

}

class TextureStandIn {
public:
    virtual ~TextureStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(int stage);
};

// FUNCTION: 0x00869890
void D3DDriver::D3DGraphicsDriver::SetTexture(void* texture, int stage)
{
    if (texture != 0) {
        ((TextureStandIn*)texture)->slot3(stage);
        return;
    }
    stateCache.SetTexture(stage, 0, false);
}
