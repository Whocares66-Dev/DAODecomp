#pragma once

#include <xutility>

struct Core
{
    template <class T> void VectorClear(bool release); // 0x0046DBD0 (<Physics::Contact>)
    int unk0;
    unsigned int *first;
    unsigned int *last;
    unsigned int *end;
    unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
};
