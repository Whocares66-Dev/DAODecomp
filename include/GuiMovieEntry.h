#pragma once
// One movie of the engine's GUI movie set (Eclipse::IGraphicsInternal at +0xF4,
// a DefaultSet<GuiMovieEntry>): 0x14 bytes. Constructors 0x0052A310 (default:
// no movie, unk4 -1), 0x0052A400 (copy); destructor 0x00528F30.
#include "gfx/GRefCount.h"
#include "Multithreading/SynchSafePointer.h"

class GFxMovieView;

class GuiMovieEntry
{
  public:
    GuiMovieEntry();
    GuiMovieEntry(GPtr<GFxMovieView> movie, int id, const Multithreading::SynchSafePointer<int> &reference);
    GuiMovieEntry(const GuiMovieEntry &other);
    ~GuiMovieEntry();
    GPtr<GFxMovieView> first;                      // +0x00
    int unk4;                                      // +0x04
    Multithreading::SynchSafePointer<int> safePtr; // +0x08
    bool dirty;                                    // +0x10
    char pad11[3];
};

// The movie set orders its entries by unk4 (signed), as the tree walks in IGraphicsInternal::AddGuiMovie
// (std::set<GuiMovieEntry>::insert 0x0052B300) compare it.
inline bool operator<(const GuiMovieEntry &a, const GuiMovieEntry &b)
{
    return a.unk4 < b.unk4;
}
