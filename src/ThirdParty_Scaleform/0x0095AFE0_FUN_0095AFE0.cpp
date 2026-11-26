// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"

// Emits GFxMovieRoot::GetMouseCursorCount (returns MouseCursorCount at +0x9B8).
#pragma inline_depth(0)
UInt ForceEmit_GFxMovieRoot_GetMouseCursorCount(const GFxMovieRoot* obj)
{
    return obj->GFxMovieRoot::GetMouseCursorCount();
}
#pragma inline_depth()

// FUNCTION: 0x0095AFE0 GFxMovieRoot::GetMouseCursorCount
