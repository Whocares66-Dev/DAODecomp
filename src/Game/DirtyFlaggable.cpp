#include "DirtyFlaggable.h"
#include "ECBase/ECDynArray.h"

ECBase::ECDynArray<void *> DirtyFlaggable::s_registry;

// From src/Game/0x00798040_DirtyFlaggable_DirtyFlaggable.cpp
// FUNCTION: 0x00798040
DirtyFlaggable::~DirtyFlaggable()
{
    void *local = this;
    s_registry.RemoveValue(local);
}
