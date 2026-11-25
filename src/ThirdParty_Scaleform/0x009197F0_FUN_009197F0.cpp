// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringHash.h"
// A second GFxStringHash with a 4-byte value (its owner and value type are not identified; the code is the same for
// any 4-byte value, and this instantiation's insert is 0x0091A5F0, not 0x0091A470): resizes the table.
// FUNCTION: 0x009197F0 std::ghash_set::set_raw_capacity
template void GFxStringHash<int>::container::set_raw_capacity(size_t);
