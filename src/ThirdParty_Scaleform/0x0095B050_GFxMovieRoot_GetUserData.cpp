// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"

// Emits GFxMovieRoot::GetUserData (returns UserData at +0x9BC).
#pragma inline_depth(0)
void* ForceEmit_GFxMovieRoot_GetUserData(const GFxMovieRoot* obj)
{
    return obj->GFxMovieRoot::GetUserData();
}
#pragma inline_depth()

// FUNCTION: 0x0095B050 GFxMovieRoot::GetUserData
