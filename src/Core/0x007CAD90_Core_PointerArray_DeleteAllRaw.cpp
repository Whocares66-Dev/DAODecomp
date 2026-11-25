namespace ECMemory {
}

#include "Core/PointerArray.h"


// FUNCTION: 0x007CAD90
void Core::PointerArray::DeleteAllRaw()
{
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        ::operator delete(((void**)data)[i]);
        ((void**)data)[i] = 0;
    }
}
