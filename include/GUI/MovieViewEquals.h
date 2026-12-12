#pragma once
// GUI::MovieViewEquals: the predicate std::find_if takes over the GUI's movie
// set (DefaultSet<GuiMovie *, LayerLess>::Find 0x00512100 through std::find_if
// 0x00511810): true for the GuiMovie whose Scaleform view is the one it holds.
// One member, the view's reference at +0 (the predicate is passed by value:
// find_if 0x00511810 and Find take and release a reference to it). operator() 0x00511070
// compares the view GuiMovie::GetMovieView 0x00510FA0 returns against it and
// releases the reference GetMovieView took.
#include "gfx/GRefCount.h"
#include "gfx/GFxPlayer.h"

class GuiMovie;

namespace GUI
{
class MovieViewEquals
{
  public:
    __forceinline explicit MovieViewEquals(GPtr<GFxMovieView> view) : view(view)
    {
    }
    bool operator()(GuiMovie *movie); // 0x00511070, ret 4

    GPtr<GFxMovieView> view; // +0x00
};
} // namespace GUI
