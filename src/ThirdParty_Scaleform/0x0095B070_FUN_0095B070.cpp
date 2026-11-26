#include "gfx/GFxPlayerImpl.h"

// Emits GFxMovieRoot::IsMovieFocused (returns MovieIsFocused at +0xAE9).
#pragma inline_depth(0)
bool ForceEmit_GFxMovieRoot_IsMovieFocused(const GFxMovieRoot* movie)
{
    return movie->GFxMovieRoot::IsMovieFocused();
}
#pragma inline_depth()

// FUNCTION: 0x0095B070 GFxMovieRoot::IsMovieFocused
