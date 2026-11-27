#include "Fesl/FeslUnknown_00420B10.h"
#include <string.h>

namespace Fesl
{

// FUNCTION: 0x00420B10
void FeslUnknown_00420B10::FUN_00420B10(int first, int second)
{
    if (!(unk90 | unk94)) {
        unk90 = first;
        unk94 = second;
    }
}

// FUNCTION: 0x00420B40
unsigned char FeslUnknown_00420B10::FUN_00420B40(unsigned int* out)
{
    if (out != 0 && unkB8 != 0) {
        out[0] = unkB0;
        out[1] = unkB4;
    }
    return unkB8;
}

// FUNCTION: 0x00420B70
unsigned char FeslUnknown_00420B10::FUN_00420B70(unsigned* out)
{
    if (out != 0 && active != 0)
        memcpy(out, data, 36);
    return active;
}

// FUNCTION: 0x00420BA0
int FeslUnknown_00420B10::FUN_00420BA0(int index) const
{
    return 0 < unk9C[index];
}

} // namespace Fesl
