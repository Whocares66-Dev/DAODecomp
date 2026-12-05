#pragma once

#include "DefaultSet.h"
#include "GuiMovieEntry.h"

namespace Eclipse
{
// The render-side movie set stores GuiMovieEntry values. The higher-level
// ScaleformManager instead stores GuiMovie pointers ordered by layer.
class GuiMovieSet
{
  public:
    typedef std::multiset<GuiMovieEntry> Set; // the tree inserts without a duplicate check
    typedef std::pair<Set::const_iterator, bool> Iterator;

    // Find's predicate for std::find_if (0x00528890, by value with its reference):
    // the entry showing the movie it holds (operator() inline in the loop 0x005283E0)
    struct SameMovie
    {
        explicit SameMovie(const GPtr<GFxMovieView> &movie); // inline, src/GUI/GuiMovieSet.cpp
        bool operator()(const GuiMovieEntry &entry) const
        {
            return entry.first == movie;
        }
        GPtr<GFxMovieView> movie;
    };

    const GuiMovieEntry &Advance(Iterator &it); // 0x00528380
    Iterator Find(GPtr<GFxMovieView> movie);    // 0x00528A30
    ~GuiMovieSet();                             // 0x0052A7B0

    Set set;
    GuiMovieEntry *defaultValue;
};
} // namespace Eclipse

#ifndef ECLIPSE_GUI_MOVIE_SET_NOINLINE_DESTRUCTOR
inline Eclipse::GuiMovieSet::~GuiMovieSet()
{
}
#endif

template <> class DefaultSet<GuiMovieEntry> : public Eclipse::GuiMovieSet
{
  public:
    explicit DefaultSet(GuiMovieEntry defaultEntry); // 0x0052A8D0
    ~DefaultSet();                                   // 0x0052A980

    const GuiMovieEntry &Begin(Iterator &it); // 0x006AD480
    Iterator Erase(Iterator &it);             // 0x005293D0
    void Insert(const GuiMovieEntry &entry);  // 0x0052B440
};
