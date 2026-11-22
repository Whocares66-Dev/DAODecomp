#include <string.h>
#include "Elem16.h"  // verified class header (tools/adopt.py)
// Scaleform-style array of 16-byte elements: InsertAt.
struct Array16 {
    Elem16* data; unsigned size;
    void FUN_009243E0(unsigned capacity);
    void FUN_009261F0(unsigned index, const Elem16* value);
};
// FUNCTION: 0x009261F0
void Array16::FUN_009261F0(unsigned index, const Elem16* value)
{
    FUN_009243E0(size + 1);
    if (index < size - 1)
    {
        memmove(reinterpret_cast<unsigned (*)[4]>(data) + index + 1,
                reinterpret_cast<unsigned (*)[4]>(data) + index, (size - index - 1) * 16);
    }
    unsigned* dst = reinterpret_cast<unsigned*>(data) + index * 4;
    if (dst)
    {
        memcpy(dst, value, 16);
    }
}
