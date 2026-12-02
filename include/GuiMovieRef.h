#pragma once

#include "gfx/GRefCount.h"
#include <stddef.h>

class GFxMovieView;

class GuiMovieRef
{
  public:
    explicit GuiMovieRef(GPtr<GFxMovieView> view); // 0x00528100
    GPtr<GFxMovieView> movie;
};
typedef char GuiMovieRef_off_movie[offsetof(GuiMovieRef, movie) == 0x0 ? 1 : -1];
typedef char GuiMovieRef_size[sizeof(GuiMovieRef) == 0x4 ? 1 : -1];
