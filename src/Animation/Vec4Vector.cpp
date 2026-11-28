#include "Vec4Vector.h"

// From src/Animation/0x00A5FFE0_Vec4Vector_Reserve.cpp
// FUNCTION: 0x00A5FFE0
void Vec4Vector::Reserve(unsigned int n)
{
    int cap;
    if (begin == 0)
    {
        cap = 0;
    }
    else
    {
        cap = (end - begin) >> 4;
    }
    if (n > (unsigned int)cap)
    {
        FUN_00A5F690(n);
    }
}
