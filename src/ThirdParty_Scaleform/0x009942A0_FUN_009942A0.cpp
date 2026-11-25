// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextDocView.h"
// GFxTextDocView::FontCache (ghash_identity<const GFxTextFormat*, GPtr<GFxFontHandle> >): inserts a node with its hash.
// The one-argument add is a function of its own.
template<> template<> void GFxTextDocView::FontCache::container::add<GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> > >(const GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> >&);
// FUNCTION: 0x009942A0 std::ghash_set::add
template void GFxTextDocView::FontCache::container::add<GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> > >(const GTL::ghash_node<const GFxTextFormat*, GPtr<GFxFontHandle>, GTL::gidentity_hash<const GFxTextFormat*> >&, size_t);
