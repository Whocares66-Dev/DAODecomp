#pragma once
// The game's jpeg support state (not in the SDK: GFxState::State_JpegSupport = 0x1C). Its constructor 0x00510E80
// stores the state type and then calls FUN_0041B810 on the global DAT_00C3FAD8; the vftable has five slots after
// the destructor, whose bodies are not named yet.
#include "GFxState.h"

class GFxJpegSupport : public GFxState {
public:
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    GFxJpegSupport();
};

#include "GFxSharedState.h"
inline void GFxSharedState::SetJpegSupport(GFxJpegSupport* pjpeg) { SetState(GFxState::State_JpegSupport, pjpeg); }
