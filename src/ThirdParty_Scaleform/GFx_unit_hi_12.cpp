// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"

// From src/ThirdParty_Scaleform/0x009AA900_FUN_009AA900.cpp
// FUNCTION: 0x009AA900 std::ghash_set::find_index_core
template SPInt GFxTextStyleManager::StyleHash::container::find_index_core<GFxTextStyleKey>(const GFxTextStyleKey &,
                                                                                           UPInt) const;
