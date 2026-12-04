#include "Math/Matrix4x4fArray.h"

namespace ECMemory
{
}

// From src/Core/0x00A56710_Math_Matrix4x4fArray_Matrix4x4fArray.cpp
// FUNCTION: 0x00A56710
Math::Matrix4x4fArray::Matrix4x4fArray(unsigned int n)
{
    this->data = 0;
    this->count = n;
    if (n > 0)
    {
        this->data = new Math::Matrix4x4fUA[n];
    }
}

// From src/Core/0x00A567B0_Math_Matrix4x4fArray_Clear.cpp
// FUNCTION: 0x00A567B0
void Math::Matrix4x4fArray::Clear()
{
    delete[] this->data;
    this->data = 0;
    this->count = 0;
}

// From src/Core/0x00A567F0_Math_Matrix4x4fArray_Resize.cpp
// FUNCTION: 0x00A567F0
void Math::Matrix4x4fArray::Resize(unsigned int count)
{
    if (count > 0)
    {
        Math::Matrix4x4fUA *newData = new Math::Matrix4x4fUA[count];
        unsigned int n = this->count;
        if (count < n)
        {
            n = count;
        }
        for (unsigned int i = 0; i < n; ++i)
        {
            newData[i] = this->data[i];
        }
        delete[] this->data;
        this->count = count;
        this->data = newData;
    }
    else
    {
        Clear();
    }
}

// FUNCTION: 0x00A572D0
Math::Matrix4x4fArray::~Matrix4x4fArray()
{
    Clear();
}
