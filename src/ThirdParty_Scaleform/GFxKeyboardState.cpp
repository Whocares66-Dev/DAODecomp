#include "../../include/GFxKeyboardState.h"
#include <string.h>

GFxKeyboardState::KeyQueue::KeyQueue()
{
    PutIdx = GetIdx = Count = 0;
}

// From src/ThirdParty_Scaleform/0x009B4120_FUN_009B4120.cpp
// FUNCTION: 0x009B4120
GFxKeyboardState::GFxKeyboardState()
{
    memset(Keymap, 0, sizeof(Keymap));
    memset(Toggled, 0, sizeof(Toggled));
}
