#include "gfx/GFxButtonCharacter.h"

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
