#include "ByteArray.h"

// FUNCTION: 0x00666E70
void ByteArray::Resize(unsigned int size)
{
    unsigned char *dst;
    if (size > 0)
    {
        dst = new unsigned char[size]();
        unsigned int i;
        unsigned int n = count;
        if (size < n)
        {
            n = size;
        }
        i = 0;
        while (i < n)
        {
            dst[i] = static_cast<unsigned char *>(data)[i];
            ++i;
        }
        ::operator delete(data);
        data = dst;
        count = size;
    }
    else
    {
        Core::PointerArray::Free();
    }
}
