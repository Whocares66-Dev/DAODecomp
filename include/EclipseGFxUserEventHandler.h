#pragma once
// EclipseGFxUserEventHandler: the game's GFx user-event handler state, 0x14
// bytes (the allocation at 0x005161BF pushes 0x14; the GFxState constructor
// 0x00510E10 is called with state type 7, then the vftable 0x00AF53D4 is stored
// at +0, 0x005161EC..0x005161F1). RTTI bases: GFxUserEventHandler (+0),
// GFxState, GRefCountBaseImpl. Vftable 2 slots: 0 the scalar deleting
// destructor 0x00511370, 1 HandleEvent = 0x00738C90 (Stub::NoOp_8: it ignores
// the event). No members.
#include "GFxUserEventHandler.h"

class EclipseGFxUserEventHandler : public GFxUserEventHandler
{
  public:
    // Implicit destructor folds with GFxState's scalar deleting destructor (slot 0, 0x00511370).
    virtual void HandleEvent(GFxMovieView *pmovie,
                             const GFxEvent &event); // slot 1, 0x00738C90
};
typedef char EclipseGFxUserEventHandler_size[sizeof(EclipseGFxUserEventHandler) == 0x14 ? 1 : -1];
