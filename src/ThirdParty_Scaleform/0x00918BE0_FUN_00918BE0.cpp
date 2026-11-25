// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"
#include "gfx/GFxString.h"
// ghash<GFxResourceId, GFxString> (GFxMovieDataDef::InvExports's type): empties and frees the table.
// FUNCTION: 0x00918BE0 std::ghash_set::clear
template void GTL::ghash<GFxResourceId, GFxString>::container::clear();
