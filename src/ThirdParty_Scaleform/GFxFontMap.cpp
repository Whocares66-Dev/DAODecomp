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

// FUNCTION: 0x0090DA20 GFxString::operator==

// FUNCTION: 0x0090DA70 GFxString::GFxString

// FUNCTION: 0x0090DA90 std::ghash_node::~ghash_node

// FUNCTION: 0x0090DAD0 std::ghash_node::ghash_node

// FUNCTION: 0x0090DB20 std::ghashset_entry::ghashset_entry

// FUNCTION: 0x0090DB70 std::ghashset_entry::ghashset_entry

// FUNCTION: 0x0090DBC0 std::ghash_set::find_index_core
template ptrdiff_t FontMapSet::find_index_core<GFxString::NoCaseKey>(const GFxString::NoCaseKey &, size_t) const;

// FUNCTION: 0x0090DC80 std::ghash_set::find_index_core
template ptrdiff_t FontMapSet::find_index_core<FontMapNode::node_ref>(const FontMapNode::node_ref &, size_t) const;

// FUNCTION: 0x0090DD60 std::ghash_set::clear
template void FontMapSet::clear();

// FUNCTION: 0x0090DDF0 std::ghash_set::set_raw_capacity
template void FontMapSet::set_raw_capacity(size_t);

// FUNCTION: 0x0090DF90 GFxStringHash::get_CaseInsensitive
template GFxFontMap::MapEntry *GFxStringHash<GFxFontMap::MapEntry>::get_CaseInsensitive(const GFxString &);

// FUNCTION: 0x0090DFF0 std::ghash_set::add
template void FontMapSet::add<FontMapNode>(const FontMapNode &, size_t);

// FUNCTION: 0x0090E180
bool GFxFontMap::GetFontMapping(MapEntry *entryArg, const char *fontNameArg)
{
    if (!pImpl)
        return 0;
    MapEntry *foundVar;
    {
        GFxString nameVar(fontNameArg);
        foundVar = pImpl->Fonts.get_CaseInsensitive(nameVar);
    }
    if (foundVar)
    {
        *entryArg = *foundVar;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0090E200 std::ghash_set::add
template void FontMapSet::add<FontMapNode::node_ref>(const FontMapNode::node_ref &, size_t);

// FUNCTION: 0x0090E3C0 std::ghash_set::set
template void FontMapSet::set<FontMapNode::node_ref>(const FontMapNode::node_ref &);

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
bool GFxFontMap::MapFont(const char *fontName, const char *newFontName, MapFontFlags flags, Float scaleFactor)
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
