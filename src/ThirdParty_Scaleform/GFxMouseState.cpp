// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxButton.h"

// From src/ThirdParty_Scaleform/0x00951670_GFxMouseState_GFxMouseState.cpp
// FUNCTION: 0x00951670
GFxMouseState::GFxMouseState()
{
    LastPosition.y = 0.0f;
    LastPosition.x = 0.0f;
    unk2C_0 = 0;
    unk2C_1 = 0;
    MouseInsideEntityLast = 0;
    unk2C_3 = 0;
    unk2C_4 = 0;
    unk28 = 0;
    PrevButtonsState = 0;
    CurButtonsState = 0;
}
