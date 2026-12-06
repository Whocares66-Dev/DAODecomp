#include "PCH/CorePCH.h"
#include "Endian.h"

// From src/Messaging/0x004EDD00_Endian_SwapColorArray.cpp
// FUNCTION: 0x004EDD00
void Endian::SwapColorArray(void *p, int count)
{
    if ((unsigned)count > 0)
    {
        Endian *e = (Endian *)p;
        do
        {
            e->SwapVector4();
            e = (Endian *)((char *)e + 0x10);
            count = count - 1;
        } while (count != 0);
    }
}
