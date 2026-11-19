#include <intrin.h>

extern "C" void * __cdecl memset(void*dst, int value, size_t count);

namespace Renderer {
class LightState {
public:
    int pad0[0x10];
    int lightParams[0x34];
    int pad1[(0x1f4 - 0x110) / 4];
    int staticRegisters;
    int dynamicRegisters;
    int pad2[(0x208 - 0x1fc) / 4];
    int unk208;
    void Reset(int value);
};
}

// FUNCTION: 0x0046A4E0
void Renderer::LightState::Reset(int value)
{
    unk208 = value;
    _ReadWriteBarrier();
    dynamicRegisters = 2;
    staticRegisters = 3;
    switch (value) {
    case 1:
        memset(lightParams, 0, 0xd0);
        break;
    default:
        memset(lightParams, 0, 0xd0);
        break;
    }
}
