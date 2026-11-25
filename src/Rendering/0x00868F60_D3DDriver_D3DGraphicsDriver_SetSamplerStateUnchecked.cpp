#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)

namespace D3DDriver {

}

// FUNCTION: 0x00868F60
void D3DDriver::D3DGraphicsDriver::SetSamplerStateUnchecked(int sampler, int state, int value)
{
    switch (state) {
    case 6:
    case 8:
    case 11:
        break;
    default:
        value = samplerStateValueTable[value];
        break;
    }
    stateCache.SetSamplerState(sampler, s_samplerStateToD3D[state], value, false);
}
