// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-

#include "Fesl/FeslUnknown_00424420.h"

namespace Fesl
{

// FUNCTION: 0x00424420
FeslUnknown_00424420::FeslUnknown_00424420()
{
    data = 0;
    length = 0;
    capacity = 0;
    unk24 = 0;
    status = 0;
    flags = 0;
    messageType = 0;
    format = 4;
    unk2C = false;
    unk34 = 0;
    unk30 = 0;
    unk38 = 0;
    unk3C = false;
}

// FUNCTION: 0x00424460
FeslUnknown_00424420::FeslUnknown_00424420(unsigned char *buffer, int size)
{
    data = buffer;
    capacity = size;
    length = 0;
    unk24 = 0;
    status = 0;
    flags = 0;
    messageType = 0;
    if (buffer)
        *buffer = 0;
    format = 4;
    unk2C = false;
    unk34 = 0;
    unk30 = 0;
    unk38 = 1;
    unk3C = false;
}

} // namespace Fesl
