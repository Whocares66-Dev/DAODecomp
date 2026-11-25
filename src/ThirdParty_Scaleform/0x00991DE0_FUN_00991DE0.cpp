// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextDocView.h"
// GFxTextDocView::FontCache (ghash_identity<const GFxTextFormat*, GPtr<GFxFontHandle> >): finds a key and value pair's key in its chain.
// FUNCTION: 0x00991DE0 std::ghash_set::find_index_core
template ptrdiff_t GFxTextDocView::FontCache::container::find_index_core<GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> >::node_ref>(const GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> >::node_ref&, size_t) const;
