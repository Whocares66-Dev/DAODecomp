// GFxState's constructor and destructor are the SDK's inline members (gfx/GFxState.h). The game has one out-of-line
// copy of each, emitted by the engine units that construct states (they are built with /EHsc, so the copies keep an
// unwind frame).
#include "../../include/GFxState.h"

#pragma auto_inline(off)

// The constructor emits the class's vftable here, with the compiler's deleting destructor.
// FUNCTION: 0x00510E10 GFxState::GFxState
// FUNCTION: 0x00510E70 GFxState::~GFxState
GFxState* EmitGFxState(void* where)
{
    return ::new(where) GFxState(GFxState::State_None);
}
