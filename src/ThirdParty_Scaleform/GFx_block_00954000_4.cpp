// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/Text/GFxTextCore.h"

// FUNCTION: 0x00956180
GFxTextAllocator *GFxMovieRoot::GetTextAllocator()
{
    if (!pTextAllocator)
        pTextAllocator = *new GFxTextAllocator();
    return pTextAllocator;
}
