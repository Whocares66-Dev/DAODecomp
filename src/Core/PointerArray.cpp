#include "Core/PointerArray.h"
#include "IRoomLayout.h"
#include "PtrVector.h"
#include <vector>

void dao_emit_PointerArray_Free(Core::PointerArray *p)
{
    p->Free();
}

// From src/Core/0x007CAD90_Core_PointerArray_DeleteAllRaw.cpp
// FUNCTION: 0x007CAD90
void Core::PointerArray::DeleteAllRaw()
{
    for (unsigned i = 0; i < (unsigned)count; ++i)
    {
        ::operator delete(((void **)data)[i]);
        ((void **)data)[i] = 0;
    }
}
