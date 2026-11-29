#include "GFxKeyboardState.h"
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

// FUNCTION: 0x009B3C50
bool GFxKeyboardState::IsKeyDown(int code) const
{
    if (static_cast<unsigned>(code) <= 0xe4)
    {
        int byteIndex = code >> 3;
        unsigned char mask = 1 << (code - byteIndex * 8);
        if (Keymap[byteIndex] & mask)
            return true;
        return false;
    }
    return false;
}

// FUNCTION: 0x009B3C90
bool GFxKeyboardState::IsKeyToggled(int code) const
{
    switch (code)
    {
    case GFxKey::CapsLock:
        return Toggled[1];
    case GFxKey::NumLock:
        return Toggled[0];
    case GFxKey::ScrollLock:
        return Toggled[2];
    default:
        return false;
    }
}
