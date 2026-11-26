#include "Core/PointerArray.h"

// From src/Core/0x005C8650_Core_PointerArray_Free.cpp
// FUNCTION: 0x005C8650
void Core::PointerArray::Free()
{
    ::operator delete(data);
    data = 0;
    count = 0;
}

// From src/Core/0x007CAD90_Core_PointerArray_DeleteAllRaw.cpp
// FUNCTION: 0x007CAD90
void Core::PointerArray::DeleteAllRaw()
{
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        ::operator delete(((void**)data)[i]);
        ((void**)data)[i] = 0;
    }
}
