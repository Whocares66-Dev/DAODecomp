#include "../../include/Container12.h"

void* operator_new(unsigned int size);

// From src/Core/0x0067A850_Container12_Container12.cpp
// FUNCTION: 0x0067A850
Container12::Container12()
{
    data = new Inner();
}
