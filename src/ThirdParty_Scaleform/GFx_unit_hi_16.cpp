// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"

template <>
template <>
SPInt GFxTextStyleManager::StyleHash::container::find_index_core(const GFxTextStyleKey &key, UPInt hashValue) const;

// Looks up a style by type and string name in the style hash table.
// From src/ThirdParty_Scaleform/0x009ABC60_FUN_009ABC60.cpp
// FUNCTION: 0x009ABC60
const GFxTextStyle *GFxTextStyleManager::GetStyle(GFxTextStyleKey::KeyType type, const GFxString &name) const
{
    GFxTextStyle *const *ppstyle = Styles.get(GFxTextStyleKey(type, name));
    return ppstyle ? *ppstyle : 0;
}
