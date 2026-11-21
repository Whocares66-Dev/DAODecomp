#include "../../include/Graphics/MemoryFootprintTally.h"

// From src/Rendering/0x008707A0_Graphics_MemoryFootprintTally_Add.cpp
// FUNCTION: 0x008707A0
void Graphics::MemoryFootprintTally::Add(unsigned int key, int bytes)
{
    int idx = 4;
    if (!(flags & 0x10)) {
        if (flags & 8)
            idx = 3;
        else if (flags & 4)
            idx = 2;
        else if (flags & 2)
            idx = 1;
        else if (flags & 1)
            idx = 0;
    }
    unsigned int k = key;
    if (!seen.Contains(&k)) {
        counts[idx] += bytes;
        seen.Insert(&k);
    }
}
