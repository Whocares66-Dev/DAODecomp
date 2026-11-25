#include "D3DDriver/D3DGraphicsDriver.h"
#include <string.h>

namespace D3DDriver {

}

struct GammaRamp {
    unsigned short red[256];
    unsigned short green[256];
    unsigned short blue[256];
};

// FUNCTION: 0x00869C30
void D3DDriver::D3DGraphicsDriver::SetGammaRamp(const int* red, const int* green, const int* blue)
{
    if (device != 0) {
        GammaRamp ramp;
        memcpy(ramp.red, red, 512);
        memcpy(ramp.green, green, 512);
        memcpy(ramp.blue, blue, 512);
        ((int (__stdcall*)(void*, unsigned int, unsigned int, void*))(*(void***)device)[0x54 / 4])(device, 0, 0, &ramp);
    }
}
