// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxImageResource.h"
#include "gfx/GFxResourceHandle.h"

// FUNCTION: 0x0095BA80 GFxResourcePtr<GFxImageResource>::operator=
template GFxResourcePtr<GFxImageResource> &
GFxResourcePtr<GFxImageResource>::operator=(
    const GFxResourcePtr<GFxImageResource> &);
