// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

#include "gfx/GFxLoaderImpl.h"

GFxMovieHeaderData &(GFxMovieHeaderData::*EmitMovieHeaderAssignment())(const GFxMovieHeaderData &)
{
    return &GFxMovieHeaderData::operator=;
}

// FUNCTION: 0x00918390 GFxMovieHeaderData::operator=
