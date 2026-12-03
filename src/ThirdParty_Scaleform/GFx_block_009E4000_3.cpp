// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTessellator.h"

template <> void GPodVector<bool>::capacity(unsigned cap, unsigned extraTail);

// Sets an indexed byte, filling gaps with ones and clearing byte zero on first
// growth past it.
// From src/ThirdParty_Scaleform/0x009E59A0_FUN_009E59A0.cpp
// FUNCTION: 0x009E59A0
void GTessellator::SetStyleVisibility(unsigned style, bool visible)
{
    unsigned oldSize = VisibleStyles.size();
    if (style >= VisibleStyles.size())
    {
        if (style >= VisibleStyles.capacity())
        {
            GPodVector<bool> t(VisibleStyles);
            VisibleStyles.capacity(style + 1, 32);
            unsigned i;
            for (i = 0; i < t.size(); i++)
                VisibleStyles.add(t[i]);
        }
        for (unsigned i = VisibleStyles.size(); i <= style; i++)
            VisibleStyles.add(true);
    }
    VisibleStyles[style] = visible;
    if (oldSize == 0 && style > 0)
        VisibleStyles[0] = false;
}
