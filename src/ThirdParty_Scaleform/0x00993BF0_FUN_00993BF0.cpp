// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextDocView.h"
// GFxTextDocView::FontCache (ghash_identity<const GFxTextFormat*, GPtr<GFxFontHandle> >): resizes the table.
// The exe calls clear out of line here (0x00993AD0).
template<> void GFxTextDocView::FontCache::container::clear();
// FUNCTION: 0x00993BF0 std::ghash_set::set_raw_capacity
template void GFxTextDocView::FontCache::container::set_raw_capacity(size_t);
