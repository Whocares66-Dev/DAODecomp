#include "GraphicsStructures/Object.h"

// FUNCTION: 0x005494F0
// The array's element type is not known: a walk over 4-byte elements that does nothing with them.
void GraphicsStructures::Object::vfunction1(void* array)
{
    ECBase::ECDynArray<void*>* a = (ECBase::ECDynArray<void*>*)array;
    void** it = a->Begin();
    while (it != a->End()) {
        ++it;
    }
}