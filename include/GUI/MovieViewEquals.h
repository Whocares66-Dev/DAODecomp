#pragma once
// GUI::MovieViewEquals: a predicate (a function object for a std algorithm over
// the GUI's movie list) that is true for the GuiMovie whose Scaleform view is
// the one it holds. One member, a GFxMovieView* at +0: operator() 0x00511070
// compares the view GuiMovie::GetMovieView 0x00510FA0 returns against [this+0]
// and releases the reference GetMovieView took. No virtual functions. Instances
// are stack temporaries, so no allocation proves the size (4); no size assert.
class GuiMovie;
class GFxMovieView;

namespace GUI
{
class MovieViewEquals
{
  public:
    bool operator()(GuiMovie *movie); // 0x00511070, ret 4

    GFxMovieView *view; // +0x00
};
} // namespace GUI
