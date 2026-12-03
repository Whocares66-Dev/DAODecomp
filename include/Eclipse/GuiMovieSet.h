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
    typedef std::multiset<GuiMovieEntry> Set; // the tree inserts without the uniqueness test (0x0052B300)
    typedef std::pair<Set::const_iterator, bool> Iterator;

    const GuiMovieEntry &Advance(Iterator &it); // 0x00528380
    Iterator Find(GPtr<GFxMovieView> movie);    // 0x00528A30

    Set set;
    GuiMovieEntry *defaultValue;
};
} // namespace Eclipse

template <> class DefaultSet<GuiMovieEntry> : public Eclipse::GuiMovieSet
{
  public:
    explicit DefaultSet(GuiMovieEntry defaultEntry); // 0x0052A8D0
    ~DefaultSet();                                   // 0x0052A980

    const GuiMovieEntry &Begin(Iterator &it); // 0x006AD480
    Iterator Erase(Iterator &it);             // 0x005293D0
    void Insert(const GuiMovieEntry &entry);  // 0x0052B440
};
