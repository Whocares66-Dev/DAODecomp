// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxButtonCharacter.h"
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x0096EBF0
void GFxButtonCharacter::SetScale9Grid(const GFxScale9Grid* grid)
{
    GFxScale9Grid* old = pScale9Grid;
    const bool changed = (grid != 0) != (old != 0);
    if (!grid)
    {
        GFxScale9Grid::operator delete(old);
        SetScale9GridExists(false);
        pScale9Grid = 0;
    }
    else
    {
        if (!old)
            pScale9Grid = new GFxScale9Grid;
        *pScale9Grid = *grid;
        SetScale9GridExists(true);
    }
    GetMovieRoot()->SetDirtyFlag();
    if (changed)
        PropagateScale9GridExists();
}

// Dispatches a rollover event when the movie root permits it.
// FUNCTION: 0x00970350
void GFxButtonCharacter::OnGettingKeyboardFocus()
{
    GFxMovieRoot* root = GetMovieRoot();
    if (root && !root->DisableFocusRolloverEvent.IsTrue())
        OnButtonEvent(GFxEventId::Event_RollOver);
}

// Returns the standard member bitmask for GFxButtonCharacter (slot 59, +0xEC).
// FUNCTION: 0x00970410
UInt32 GFxButtonCharacter::GetStandardMemberBitMask() const
{
    return UInt32(
        M_BitMask_PhysicalMembers |
        M_BitMask_CommonMembers |
        (1 << M_target) |
        (1 << M_url) |
        (1 << M_blendMode) |
        (1 << M_cacheAsBitmap) |
        (1 << M_filters) |
        (1 << M_focusrect) |
        (1 << M_enabled) |
        (1 << M_trackAsMenu) |
        (1 << M_tabEnabled) |
        (1 << M_tabIndex) |
        (1 << M_useHandCursor) |
        (1 << M_quality) |
        (1 << M_highquality) |
        (1 << M_soundbuftime) |
        (1 << M_xmouse) |
        (1 << M_ymouse)
    );
}
