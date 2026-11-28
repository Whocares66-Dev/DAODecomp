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

// FUNCTION: 0x007CB2F0
template <> void FixedArray<unsigned int>::Resize(unsigned int count)
{
    if (count > 0)
    {
        unsigned int *dst = new unsigned int[count]();
        unsigned int n = this->count;
        if (count < this->count)
            n = count;
        unsigned int i = 0;
        if (n > 0)
        {
            do
            {
                dst[i] = Data()[i];
                ++i;
            } while (i < n);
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

// FUNCTION: 0x00750FD0
template <> void FixedArray<unsigned int>::Copy(const FixedArray &source, unsigned int count)
{
    this->count = count;
    if (count <= 0)
        return;
    data = new unsigned int[count]();
    unsigned int i = 0;
    if (this->count > 0)
    {
        do
        {
            Data()[i] = source.Data()[i];
            ++i;
        } while (i < this->count);
    }
}

// FUNCTION: 0x00751040
template <> FixedArray<unsigned int>::FixedArray(const FixedArray &source)
{
    data = 0;
    count = 0;
    Copy(source, source.count);
}
