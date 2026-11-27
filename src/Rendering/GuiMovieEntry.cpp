#include "GFxMovieView.h"
#include "GuiMovieEntry.h"

// FUNCTION: 0x0052A310
GuiMovieEntry::GuiMovieEntry() : unk4(-1), safePtr(0) {}

// FUNCTION: 0x0052A370
GuiMovieEntry::GuiMovieEntry(
    GPtr<GFxMovieView> movie, int id,
    const Multithreading::SynchSafePointer<int> &reference)
    : first(movie), unk4(id), safePtr(reference) {}

// FUNCTION: 0x0052A400
GuiMovieEntry::GuiMovieEntry(const GuiMovieEntry &other)
    : first(other.first), unk4(other.unk4), safePtr(other.safePtr) {}
