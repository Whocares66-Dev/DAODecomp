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

// FUNCTION: 0x00843090
void PtrVector::DeleteAll(unsigned char release)
{
    std::vector<void *> &items = *reinterpret_cast<std::vector<void *> *>(this);
    size_t count = items.size();
    for (size_t i = 0; i < count; ++i)
    {
        void *item = items[i];
        ::operator delete(item);
    }
    if (release)
    {
        items.clear();
        std::vector<void *> empty;
        empty.swap(items);
    }
    else
    {
        items.resize(0, 0);
    }
}
