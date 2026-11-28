#pragma once
// DirtyFlaggable's inline constructor (see DirtyFlaggable.h). Include after the
// real <vector>.
#include <vector>
#include "DirtyFlaggable.h"

inline DirtyFlaggable::DirtyFlaggable() : dirty(false)
{
    DirtyFlaggable *self = this;
    reinterpret_cast<std::vector<DirtyFlaggable *> &>(s_registry).push_back(self);
}
