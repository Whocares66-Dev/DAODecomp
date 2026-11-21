#include "../../include/GFxState.h"

// FUNCTION: 0x00510E10
GFxState::GFxState(int stateType)
{
    unk10 = stateType;
    SetRefCountMode(1);
}

// FUNCTION: 0x00510E70
GFxState::~GFxState() {}
