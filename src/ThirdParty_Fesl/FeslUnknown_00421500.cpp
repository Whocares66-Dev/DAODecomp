#include "Fesl/FeslUnknown_00421500.h"

namespace Fesl
{

// FUNCTION: 0x00421500
FeslUnknown_00421500::FeslUnknown_00421500(unsigned** buffer)
{
    unsigned char* value = reinterpret_cast<unsigned char*>(*buffer);
    unsigned* p = (unsigned*)((reinterpret_cast<unsigned>(value) + 3) & 0xfffffffc);
    first = p;
    unsigned* limit = (unsigned*)(value + 0x364);
    while (p < limit) {
        *p = (unsigned)(p + 7);
        p += 7;
    }
    *p = 0;
    begin = (void*)value;
    end = (void*)(value + 0x380);
    stride = 0x1c;
}

} // namespace Fesl
