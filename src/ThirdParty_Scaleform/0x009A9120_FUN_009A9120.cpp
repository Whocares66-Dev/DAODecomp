// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GTLTypes.h"
#include "gfx/GFxString.h"

struct GFxTextStyleKey
{
    int Type;
    GFxString Value;
    UPInt HashValue;
};

struct GFxTextStyleKeyHash
{
    size_t operator()(const GFxTextStyleKey& k) const { return k.HashValue; }
};

class GFxTextStyle;
typedef GTL::ghash_uncached<GFxTextStyleKey, GFxTextStyle*, GFxTextStyleKeyHash> GFxTextStyleHash;

// GFxTextStyleManager style hash: steps an iterator to the next occupied entry.
// FUNCTION: 0x009A9120 std::ghash_set::const_iterator::operator++
template void GFxTextStyleHash::container::const_iterator::operator++();
