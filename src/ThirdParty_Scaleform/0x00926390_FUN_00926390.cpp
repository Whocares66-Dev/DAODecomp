// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"
// GASObject::WatchpointHash: empties and frees the table.
// FUNCTION: 0x00926390 std::ghash_set::clear
template void GASObject::WatchpointHash::container::clear();
