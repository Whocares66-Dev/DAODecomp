#include "Core/PointerArray.h"
#include "IRoomLayout.h"
#include "PtrVector.h"
#include <vector>

void dao_emit_PointerArray_Free(Core::PointerArray *p)
{
    p->Free();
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
