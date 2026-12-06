#include "PCH/CorePCH.h"
#include "FixedArray.h"
#include <new>

// FUNCTION: 0x00455B30
template <> FixedArray<unsigned int>::FixedArray(unsigned int count)
{
    data = 0;
    this->count = count;
    if (count > 0)
    {
        data = new unsigned int[count]();
    }
}
