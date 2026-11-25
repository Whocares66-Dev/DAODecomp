// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextDocView.h"
// GFxTextDocView::FontCache (ghash_identity<const GFxTextFormat*, GPtr<GFxFontHandle> >): finds a key in its chain.
// FUNCTION: 0x00991B20 std::ghash_set::find_index_core
template ptrdiff_t GFxTextDocView::FontCache::container::find_index_core<const GFxTextFormat*>(const GFxTextFormat* const&, size_t) const;
