// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTLTypes.h"
// A ghash_identity of UInt16 to UInt16 (8-byte entries; GFxFontData::CodeTable's loader 0x009637A0 adds to it):
// resizes the table.
// FUNCTION: 0x00960CE0 std::ghash_set::set_raw_capacity
template void GTL::ghash_identity<UInt16, UInt16>::container::set_raw_capacity(size_t);
