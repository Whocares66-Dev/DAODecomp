#include "GFxMovieView.h"
#include "GuiMovieEntry.h"

// FUNCTION: 0x0052A370
GuiMovieEntry::GuiMovieEntry(GPtr<GFxMovieView> movie, int id, const Multithreading::SynchSafePointer<int>& reference)
    : first(movie), unk4(id), safePtr(reference)
{
}
