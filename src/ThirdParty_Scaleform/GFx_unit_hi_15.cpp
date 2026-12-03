// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxStyleSheet.h"

// From src/ThirdParty_Scaleform/0x009ABA10_FUN_009ABA10.cpp
// FUNCTION: 0x009ABA10
void GFxTextStyleManager::ClearStyles()
{
    for (StyleHash::iterator it = Styles.begin(); it != Styles.end(); ++it)
    {
        delete it->second;
    }
    Styles.clear();
}
