#pragma once
// DirtyFlaggable's inline constructor (see DirtyFlaggable.h). Include after the
// real <vector>.
#include <vector>
#include "ECBase/ECDynArray.h"
#include "DirtyFlaggable.h"

inline DirtyFlaggable::DirtyFlaggable() : dirty(false)
{
    DirtyFlaggable *self = this;
    s_registry.push_back(self);
}
