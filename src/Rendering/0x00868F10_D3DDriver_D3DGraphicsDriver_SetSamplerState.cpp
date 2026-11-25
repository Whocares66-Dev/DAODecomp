#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {

}

// FUNCTION: 0x00868F10
void D3DDriver::D3DGraphicsDriver::SetSamplerState(int sampler, int state, int value)
{
    if (sampler != -1) {
        int v;
        switch (state) {
        case 6:
        case 8:
        case 11:
            v = value;
            break;
        default:
            v = samplerStateValueTable[value];
            break;
        }
        stateCache.SetSamplerState(sampler, s_samplerStateToD3D[state], v, false);
    }
}
