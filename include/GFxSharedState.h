#pragma once
// GFxSharedState as the game has it (SL, 2026-11-24). RTTI: GFxSharedState, with GFxFileConstants at +4 (after the
// vptr). Its own vftable 0x00B47F50 has 5 slots:
//   0 GetSharedImpl    0x004137B0 (returns 0)
//   1 ~GFxSharedState  0x0090C320 (scalar deleting destructor)
//   2 SetState         0x0090C2C0
//   3 GetStateAddRef   0x0090C2E0
//   4 GetStatesAddRef  0x0090C300
// GFxLoader's vftable 0x00B47F68 repeats slots 2-4 and adds CheckTagLoader 0x0090C440 (6 slots).
// The state type is the game's GFxState::StateType; the root GFxState.h does not declare that enum yet (the game's
// list is longer than the SDK copy's: the zlib support state is 0x1D), so it is an int here.
// Root GFxLoader.h, GFxLoaderImpl.h, GFxFontManagerStates.h and GFxSharedStateImpl.h still carry their own copies
// with placeholder slot names; they should include this header instead.
#include "GFxState.h"
#include "GFxResource.h"  // GFxFileConstants (the SDK class)

class GFxSharedState : public GFxFileConstants {
protected:
    virtual GFxSharedState* GetSharedImpl() const { return 0; }

public:
    virtual ~GFxSharedState() {}
    virtual void SetState(int stateType, GFxState* state);
    virtual GFxState* GetStateAddRef(int stateType) const;
    virtual void GetStatesAddRef(GFxState** states, const int* stateTypes, unsigned count) const;
};
