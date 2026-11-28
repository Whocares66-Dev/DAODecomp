#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

struct Entry
{
    unsigned type;
    unsigned unk4;
    unsigned unk8;
};

template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    unsigned packedCapacity;
    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned mode = packedCapacity >> 30;
        if (mode)
        {
            if ((unsigned char)(packedCapacity >> 31) & 1)
                if (requested < (packedCapacity & 0x3fffffff))
                    return;
            if (mode & 1)
                return;
        }
        (volatile unsigned &)packedCapacity = packedCapacity & 0xc0000000;
        T *ptr = (T *volatile &)data;
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
    void FUN_00985F50(unsigned);
    void FUN_009A9BA0(unsigned);
};
// Resizes a 12-byte element array and initializes new tokens.
// FUNCTION: 0x009A9BA0
template <class T> void GArrayDataBase<T>::FUN_009A9BA0(unsigned count)
{
    unsigned flags = packedCapacity;
    unsigned old = size;
    unsigned capacity = flags & 0x3fffffff;
    size = count;
    if (count == 0)
    {
        ReserveZero(count);
    }
    else if (count > capacity || count <= (capacity >>= 1))
    {
        FUN_00985F50(count + (count >> 2));
    }
    _ReadWriteBarrier();
    for (unsigned i = old; i < count; ++i)
    {
        T *element = data + i;
        if (element)
        {
            element->type = 11;
            element->unk4 = 0;
            element->unk8 = 0;
        }
    }
}
template void GArrayDataBase<Entry>::FUN_009A9BA0(unsigned);
