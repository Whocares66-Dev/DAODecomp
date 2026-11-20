#include <string.h>
struct Elem16 { unsigned a, b, c, d; };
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
        memmove(data + index + 1, data + index, (size - index - 1) * sizeof(Elem16));
    }
    Elem16* dst = data + index;
    if (dst)
    {
        *dst = *value;
    }
}
