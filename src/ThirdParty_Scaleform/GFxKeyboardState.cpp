// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxEvent.h"
#include <string.h>

// Listeners resolve their weak references inline.
template <> inline GWeakPtr<GFxKeyboardState::IListener>::operator GPtr<GFxKeyboardState::IListener>()
{
    CheckProxy();
    return GPtr<GFxKeyboardState::IListener>(pObject);
}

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

// FUNCTION: 0x009B3CD0
void GFxKeyboardState::SetKeyToggled(int code, bool toggle)
{
    switch (code)
    {
    case GFxKey::ScrollLock:
        Toggled[2] = toggle;
        break;
    case GFxKey::NumLock:
        Toggled[0] = toggle;
        break;
    case GFxKey::CapsLock:
        Toggled[1] = toggle;
        break;
    }
}

// FUNCTION: 0x009B3DE0
void GFxKeyboardState::NotifyListeners(GASStringContext *psc, short code, UByte ascii, UInt32 wcharCode,
                                       GFxEvent::EventType event)
{
    UPInt n = Listeners.size();
    for (UPInt i = 0; i < n; ++i)
    {
        GPtr<IListener> listener = Listeners[i];
        if (listener)
        {
            if (event == GFxEvent::KeyDown)
                listener->OnKeyDown(psc, code, ascii, wcharCode);
            else if (event == GFxEvent::KeyUp)
                listener->OnKeyUp(psc, code, ascii, wcharCode);
        }
    }
}
