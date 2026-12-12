#pragma once
// One movie of the engine's GUI movie set (Eclipse::IGraphicsInternal at +0xF4,
// a DefaultSet<GuiMovieEntry>): 0x14 bytes. Constructors 0x0052A310 (default:
// no movie, layer -1), 0x0052A400 (copy); destructor 0x00528F30.
#include "gfx/GRefCount.h"
#include "Multithreading/SynchSafePointer.h"

class GFxMovieView;
namespace Graphics
{
class Texture;
}

class GuiMovieEntry
{
  public:
    GuiMovieEntry();
    GuiMovieEntry(GPtr<GFxMovieView> movie, int id, const Multithreading::SynchSafePointer<Graphics::Texture> &reference);
    GuiMovieEntry(const GuiMovieEntry &other);
    ~GuiMovieEntry();
    GPtr<GFxMovieView> first;                      // +0x00
    int layer;                                     // +0x04
    Multithreading::SynchSafePointer<Graphics::Texture> safePtr; // +0x08
    bool dirty;                                    // +0x10
};
