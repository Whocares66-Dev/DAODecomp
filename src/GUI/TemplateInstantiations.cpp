#include "PCH/GUIPCH.h"
#include "WStringMap.h"
#include "gfx/GFxPlayer.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIBookback.h"

// From src/GUI/0x00515CE0_GuiMovieDefCache_GuiMovieDefCache.cpp
// FUNCTION: 0x00515CE0 WStringMap<GPtr<GFxMovieDef> >::WStringMap
template WStringMap<GPtr<GFxMovieDef> >::WStringMap(GPtr<GFxMovieDef>);

static __forceinline void PopBackInline(ECBase::ECDynArray<int> &arr)
{
    if (arr.InlineSize() != 0)
    {
        int *last = arr.RawLast();
        arr.RawLastRef() = last - 1;
    }
}
