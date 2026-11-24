#pragma once
// GFxMovie and GFxMovieView as the game has them (SL, 2026-11-24). From the RTTI of the one concrete movie class,
// GFxMovieRoot: GFxMovieView at +0, GFxMovie at +0 (GRefCountBase<GFxMovie>, GRefCountBaseImpl, 16 bytes), and
// GFxSharedState at +16 (vftable 0x00B4CA54). The main vftable is GFxMovieRoot's 0x00B4CA6C (52 slots); the slots
// of the two abstract classes are not declared yet.
#include "gfx/GRefCount.h"
#include "GFxSharedState.h"

class GFxMovie : public GRefCountBase<GFxMovie> {};

class GFxMovieView : public GFxMovie, public GFxSharedState {};
