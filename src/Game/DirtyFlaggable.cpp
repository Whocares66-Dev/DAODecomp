#include "DirtyFlaggable.h"
#include "ECBase/ECDynArray.h"

ECBase::ECDynArray<void *> DirtyFlaggable::s_registry;

// From src/Game/0x00798040_DirtyFlaggable_DirtyFlaggable.cpp
// FUNCTION: 0x00798040
inline __declspec(noinline) DirtyFlaggable::~DirtyFlaggable()
{
    void *local = this;
    s_registry.RemoveValue(local);
}

void dao_emit_DirtyFlaggable_dtor(DirtyFlaggable *p)
{
    p->DirtyFlaggable::~DirtyFlaggable();
}
