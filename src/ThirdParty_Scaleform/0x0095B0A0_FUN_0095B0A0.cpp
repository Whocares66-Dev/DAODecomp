#include "gfx/GFxPlayerImpl.h"

// Emits GFxMovieRoot::IsNoInvisibleAdvanceFlagSet (returns NoInvisibleAdvanceFlag at +0x9CB).
#pragma inline_depth(0)
bool ForceEmit_GFxMovieRoot_IsNoInvisibleAdvanceFlagSet(const GFxMovieRoot* movie)
{
    return movie->GFxMovieRoot::IsNoInvisibleAdvanceFlagSet();
}
#pragma inline_depth()

// FUNCTION: 0x0095B0A0 GFxMovieRoot::IsNoInvisibleAdvanceFlagSet
