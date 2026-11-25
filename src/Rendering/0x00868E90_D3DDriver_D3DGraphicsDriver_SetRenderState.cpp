#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {

}

extern const unsigned int DAT_00b2dc30[67];

// FUNCTION: 0x00868E90
void D3DDriver::D3DGraphicsDriver::SetRenderState(unsigned int state, unsigned int value)
{
    int v;
    switch (state) {
    case 9:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x20:
    case 0x23:
    case 0x2e:
        v = value;
        break;
    default:
        v = renderStateValueTable[value];
    }
    stateCache.SetRenderState(DAT_00b2dc30[state], v, false);
}
