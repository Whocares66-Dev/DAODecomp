// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTLTypes.h"
#include "gfx/GFxStringHash.h"
#include "GFxFontMap.h"

typedef GFxStringHash<GFxFontMap::MapEntry> FontMapHash;

// FUNCTION: 0x0090DFF0 std::ghash_set<std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor>::node_hashf> >::add<std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor> >
void EmitFontMapHashAdd(FontMapHash& dst, const FontMapHash& src)
{
    dst = src;
}
