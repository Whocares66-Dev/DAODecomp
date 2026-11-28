// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxPlayerImpl.h"

template <> void GTL::garray<GASValue>::resize_impl(UPInt);

// FUNCTION: 0x00927540 GFxMovieRoot::ActionEntry::~ActionEntry

#pragma inline_depth(1)
void EmitActionEntryDestructor(GFxMovieRoot::ActionEntry &entry)
{
    entry.~ActionEntry();
}
#pragma inline_depth()
