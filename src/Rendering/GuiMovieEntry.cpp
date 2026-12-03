#include "GFxMovieView.h"
#include "GuiMovieEntry.h"

// FUNCTION: 0x0052A370
GuiMovieEntry::GuiMovieEntry(GPtr<GFxMovieView> movie, int id, const Multithreading::SynchSafePointer<int> &reference)
    : first(movie), layer(id), safePtr(reference)
{
}

// FUNCTION: 0x0052A400
GuiMovieEntry::GuiMovieEntry(const GuiMovieEntry &other)
    : first(other.first), layer(other.layer), safePtr(other.safePtr)
{
}
