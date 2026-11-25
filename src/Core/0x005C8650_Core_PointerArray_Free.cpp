namespace ECMemory {
}

#include "Core/PointerArray.h"


// FUNCTION: 0x005C8650
void Core::PointerArray::Free()
{
    ::operator delete(data);
    data = 0;
    count = 0;
}
