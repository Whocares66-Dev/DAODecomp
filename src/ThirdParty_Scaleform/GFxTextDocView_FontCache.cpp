// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextDocView.h"

// FUNCTION: 0x00993BF0 std::ghash_set::set_raw_capacity
template void GFxTextDocView::FontCache::container::set_raw_capacity(size_t);

// FUNCTION: 0x009944D0 std::ghash_set::add
template void GFxTextDocView::FontCache::container::add<
    GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat *> >::node_ref>(
    const GTL::ghash_node<const GFxTextFormat *, GPtr<GFxFontHandle>,
                          GTL::gidentity_hash<const GFxTextFormat *> >::node_ref &,
    size_t);
