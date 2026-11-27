#include <vector>
#include "ItemLocation.h"
#include "ListItemLocation.h"
#include "DirtyFlaggableInline.h"
#include "Backpack.h"

// FUNCTION: 0x0080D220
Backpack::Backpack(unsigned int owner, unsigned int arg2, unsigned int arg3)
    : ListItemLocation(owner) {}
