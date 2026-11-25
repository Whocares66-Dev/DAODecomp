// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringHash.h"
// GFxStringHash<UInt> (NamedFrames's type): empties and frees the table.
// FUNCTION: 0x00918EF0 std::ghash_set::clear
template void GFxStringHash<UInt>::container::clear();
