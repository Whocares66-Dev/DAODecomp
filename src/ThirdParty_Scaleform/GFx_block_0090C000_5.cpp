// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxString.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GTLTypes.h"
#include "gfx/GFxStringHash.h"
#include "GFxFontMap.h"

typedef GTL::garray_base<GPtr<GFxMovieDataDef>, GTL::garray<GPtr<GFxMovieDataDef> > > GFxMovieDataDefPtrArrayBase;
template<> void GFxMovieDataDefPtrArrayBase::resize(UPInt);
typedef GFxStringHash<GFxFontMap::MapEntry> FontMapHash;

class GFxFontMapImpl
{
    public:
    GFxStringHash<GFxFontMap::MapEntry> FontMap;
};

// Copies the mapping registered for a font name.

// From src/ThirdParty_Scaleform/0x0090C600_FUN_0090C600.cpp
// FUNCTION: 0x0090C600
bool FUN_0090C600(GFxString* pathArg)
{
    SPInt iVar;
    for (iVar = SPInt(pathArg->GetLength()) - 1; iVar >= 0; --iVar)
    {
        UInt32 charVar = pathArg->GetCharAt(iVar);
        if ((charVar == '/') || (charVar == '\\'))
        {
            *pathArg = pathArg->Substring(0, iVar + 1);
            break;
        }
    }
    return (iVar >= 0);
}

// From src/ThirdParty_Scaleform/0x0090D8C0_FUN_0090D8C0.cpp
// FUNCTION: 0x0090D8C0 std::garray_base::push_back
template void GFxMovieDataDefPtrArrayBase::push_back(const GPtr<GFxMovieDataDef>&);

// From src/ThirdParty_Scaleform/0x0090DFF0_FUN_0090DFF0.cpp
// FUNCTION: 0x0090DFF0 std::ghash_set<std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor>::node_hashf> >::add<std::ghash_node<GFxString,GFxFontMap::MapEntry,GFxString::NoCaseHashFunctor> >
void EmitFontMapHashAdd(FontMapHash& dst, const FontMapHash& src)
{
    dst = src;
}

// From src/ThirdParty_Scaleform/0x0090E180_FUN_0090E180.cpp
// FUNCTION: 0x0090E180
bool GFxFontMap::GetFontMapping(MapEntry* entryArg, const char *fontNameArg)
{
    if (!pImpl)
        return 0;
    MapEntry* foundVar;
    {
        GFxString nameVar(fontNameArg);
        foundVar = pImpl->FontMap.get(nameVar);
    }
    if (foundVar)
    {
        *entryArg = *foundVar;
        return 1;
    }
    return 0;
}
