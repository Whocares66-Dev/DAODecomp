// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxStringHash.h"
#include "GFxFontMap.h"

typedef GFxStringHash<GFxFontMap::MapEntry> FontMapTable;
typedef FontMapTable::container FontMapSet;
typedef GTL::ghash_node<GFxString, GFxFontMap::MapEntry, GFxString::NoCaseHashFunctor> FontMapNode;

class GFxFontMapImpl : public GNewOverrideBase
{
public:
    FontMapTable Fonts;
};

// FUNCTION: 0x0090DD60 std::ghash_set::clear
template void FontMapSet::clear();

// FUNCTION: 0x0090DDF0 std::ghash_set::set_raw_capacity
template void FontMapSet::set_raw_capacity(size_t);

// FUNCTION: 0x0090DF90 GFxStringHash::get_CaseInsensitive
template GFxFontMap::MapEntry* GFxStringHash<GFxFontMap::MapEntry>::get_CaseInsensitive(const GFxString&);

// FUNCTION: 0x0090E200 std::ghash_set::add
template void FontMapSet::add<FontMapNode::node_ref>(const FontMapNode::node_ref&, size_t);

// FUNCTION: 0x0090E3C0 std::ghash_set::set
template void FontMapSet::set<FontMapNode::node_ref>(const FontMapNode::node_ref&);

// FUNCTION: 0x0090E440
GFxFontMap::GFxFontMap() : GFxState(GFxState::State_FontMap)
{
    pImpl = new GFxFontMapImpl;
}

// FUNCTION: 0x0090E490
GFxFontMap::~GFxFontMap()
{
    delete pImpl;
}

// FUNCTION: 0x0090E4E0
bool GFxFontMap::MapFont(const char* fontName, const char* newFontName, MapFontFlags flags, Float scaleFactor)
{
    if (!pImpl || !fontName)
        return false;

    GFxString key(fontName);
    if (pImpl->Fonts.get_CaseInsensitive(key))
        return false;

    MapEntry value(newFontName, flags, scaleFactor);
    pImpl->Fonts.set(key, value);
    return true;
}
