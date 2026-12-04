#pragma once
#include <set>
#include "gfx/GRefCount.h"

class GuiMovie;
class GFxMovieView;

struct LayerLess
{
    bool operator()(GuiMovie *a, GuiMovie *b) const; // 0x00510900
};

class GuiMovieSet
{
  public:
    typedef std::multiset<GuiMovie *, LayerLess> Set;
    typedef Set::const_iterator iterator;

    void DeleteAll(); // 0x00512000
    // 0x00512100 (ret 8, the result by hidden pointer): the movie showing the view,
    // found with std::find_if (0x00511810) and GUI::MovieViewEquals; the flag is
    // set when there is one
    std::pair<iterator, bool> Find(GPtr<GFxMovieView> view);
    void *Advance(void *iterator); // 0x00528380
    ~GuiMovieSet();                // 0x0052A7B0

    Set movies; // +0x00: std::set<GuiMovie*, LayerLess> (0x0C bytes)
    void *unkC; // +0x0C: default value pointer
};
