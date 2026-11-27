// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextDocView.h"

template <> void GFxTextDocView::FontCache::container::clear();

// FUNCTION: 0x00993BF0 std::ghash_set::set_raw_capacity
template void GFxTextDocView::FontCache::container::set_raw_capacity(size_t);

// GFxTextDocView::FontCache (ghash_identity<const GFxTextFormat*,
// GPtr<GFxFontHandle> >): inserts a key and value with their hash. The exe
// calls the node's assignment out of line here (0x00991DA0).
template <>
void GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>,
                     GTL::gidentity_hash<const GFxTextFormat *> >::
operator=(
    const GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>,
                          GTL::gidentity_hash<const GFxTextFormat *> >::node_ref
        &);
// FUNCTION: 0x009944D0 std::ghash_set::add
template void GFxTextDocView::FontCache::container::add<
    GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>,
                    GTL::gidentity_hash<const GFxTextFormat *> >::node_ref>(
    const GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>,
                          GTL::gidentity_hash<const GFxTextFormat *> >::node_ref
        &,
    size_t);
