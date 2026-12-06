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

// FUNCTION: 0x00652430
template <> void FixedArray<float>::Resize(unsigned int count)
{
    if (count > 0)
    {
        float *dst = new float[count]();
        unsigned int n = count < this->count ? count : this->count;
        for (unsigned int i = 0; i < n; ++i)
        {
            dst[i] = Data()[i];
        }
        ::operator delete(data);
        data = dst;
        this->count = count;
    }
    else
    {
        Free();
    }
}
