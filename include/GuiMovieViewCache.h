#pragma once
#include <map>
#include "ECBase/ECString.h"
#include "gfx/GFxPlayer.h"

// A named cache of Scaleform movie views (constructor 0x00515E40, destructor
// 0x00515F10).
class GuiMovieViewCache
{
  public:
    GuiMovieViewCache(GPtr<GFxMovieView> view);
    ~GuiMovieViewCache();
    std::map<ECBase::ECString, GPtr<GFxMovieView> > views;
    ECBase::ECString name;
    GPtr<GFxMovieView> view;
};
