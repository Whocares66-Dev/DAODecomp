#pragma once
// DirtyFlaggable's inline constructor and destructor (see DirtyFlaggable.h). Include after the
// real <vector>.
#include <vector>
#include "ECBase/ECDynArray.h"
#include "DirtyFlaggable.h"

inline DirtyFlaggable::DirtyFlaggable() : dirty(false)
{
    DirtyFlaggable *self = this;
    s_registry.push_back(self);
}

// The exe expands it in every derived destructor; its one out-of-line copy (0x00798040, among Equipment's
// functions) is called only from unwind funclets.
inline DirtyFlaggable::~DirtyFlaggable()
{
    void *self = this;
    s_registry.RemoveValue(self);
}
