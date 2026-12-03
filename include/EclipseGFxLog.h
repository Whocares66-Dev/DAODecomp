#pragma once
// EclipseGFxLog: the game's GFx log state, 0x18 bytes (the allocation at
// 0x00516035 pushes 0x18; the GFxState constructor 0x00510E10 is called with
// state type 4, then the code stores the vftable 0x00AF53EC at +0 and the
// GFxLogBase vftable 0x00AF53E0 at +0x14, 0x00516064..0x00516076). RTTI bases:
// GFxLog (+0), GFxState, GRefCountBaseImpl, GFxLogConstants. Vftable 2 slots: 0
// the scalar deleting destructor 0x00510FE0, 1 LogMessageVarg = 0x0048D0A0
// (Stub::NoOp_12: the engine's log discards the message). No members of its
// own.
#include "GFxLog.h"

class EclipseGFxLog : public GFxLog
{
  public:
    // Implicit destructor folds with GFxLog's scalar deleting destructor (slot 0, 0x00510FE0).
    virtual void LogMessageVarg(LogMessageType messageType, const char *pfmt,
                                va_list argList); // slot 1, 0x0048D0A0
};
typedef char EclipseGFxLog_size[sizeof(EclipseGFxLog) == 0x18 ? 1 : -1];
