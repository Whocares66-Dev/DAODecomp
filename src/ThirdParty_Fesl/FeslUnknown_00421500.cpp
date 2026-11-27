#include "Fesl/FeslUnknown_00421500.h"

namespace Fesl
{

// FUNCTION: 0x00421070
void FeslUnknown_00421500::FUN_00421070(char* buffer, unsigned size, unsigned stride,
                                      unsigned alignment, int unused)
{
    if (alignment < 1)
        alignment = 1;
    if (stride < sizeof(void*))
        stride = (alignment + sizeof(void*) - 1) & ~(alignment - 1);

    char* node = reinterpret_cast<char*>(
        (reinterpret_cast<unsigned>(buffer) + alignment - 1) & ~(alignment - 1));
    first = reinterpret_cast<unsigned*>(node);
    char* end = buffer + (size / stride - 1) * stride;
    while (node < end) {
        *reinterpret_cast<char**>(node) = node + stride;
        node += stride;
    }
    *reinterpret_cast<char**>(node) = 0;
}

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

// FUNCTION: 0x004258F0
FeslUnknown_00421500::FeslUnknown_00421500(char* buffer)
{
    unsigned* node = reinterpret_cast<unsigned*>((reinterpret_cast<unsigned>(buffer) + 3) & ~3U);
    first = node;
    while (node < reinterpret_cast<unsigned*>(buffer + 0x364)) {
        *node = reinterpret_cast<unsigned>(node + 7);
        node += 7;
    }
    *node = 0;
    begin = buffer;
    end = buffer + 0x380;
    stride = 0x1C;
}

} // namespace Fesl
