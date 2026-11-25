// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "gfx/GFxStringHash.h"
// The hash's owner is not identified; the instantiation is the one whose layout and calls the exe shows.
// GFxStringHash of a GPtr: finds a key in its chain.
// FUNCTION: 0x009247B0 std::ghash_set::find_index_core
template ptrdiff_t GFxStringHash<GPtr<GRefCountBaseImpl> >::container::find_index_core<GFxString>(const GFxString&, size_t) const;
