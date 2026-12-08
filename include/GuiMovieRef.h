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
