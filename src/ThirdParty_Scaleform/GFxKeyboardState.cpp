// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxKeyboardState.h"
#include <string.h>

// Listeners resolve their weak references inline.
template <> inline GWeakPtr<GFxKeyboardState::IListener>::operator GPtr<GFxKeyboardState::IListener>()
{
    CheckProxy();
    return GPtr<GFxKeyboardState::IListener>(pObject);
}

// FUNCTION: 0x009B3B40
void GFxKeyboardState::KeyQueue::ResetState()
{
    PutIdx = 0;
    GetIdx = 0;
    Count = 0;
    memset(Buffer, 0, sizeof(Buffer));
}

// FUNCTION: 0x009B3B70
void GFxKeyboardState::KeyQueue::Put(short code, UByte ascii, UInt32 wcharCode, GFxEvent::EventType event,
                                     GFxSpecialKeysState specialKeysState)
{
    if (Count >= KeyQueueSize)
        return;
    Buffer[PutIdx].code = code;
    Buffer[PutIdx].ascii = ascii;
    Buffer[PutIdx].wcharCode = wcharCode;
    Buffer[PutIdx].event = event;
    Buffer[PutIdx].specialKeysState = specialKeysState;
    if (++PutIdx >= KeyQueueSize)
        PutIdx = 0;
    ++Count;
}

// FUNCTION: 0x009B3DB0
GFxKeyboardState::KeyQueue::KeyQueue()
{
    ResetState();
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

// FUNCTION: 0x009B3C00
void GFxKeyboardState::ResetState()
{
    KeyQueue.ResetState();
    memset(Keymap, 0, sizeof(Keymap));
    memset(Toggled, 0, sizeof(Toggled));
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

// FUNCTION: 0x009B3D10
void GFxKeyboardState::SetKeyDown(int code, UByte ascii, GFxSpecialKeysState specialKeysState)
{
    if (static_cast<unsigned>(code) <= 0xe4)
    {
        int byteIndex = code >> 3;
        int scaled = byteIndex << 3;
        int bitIndex = code - scaled;
        Keymap[byteIndex] |= (UByte)(1 << bitIndex);
        KeyQueue.Put((short)code, ascii, 0, GFxEvent::KeyDown, specialKeysState);
    }
}

// FUNCTION: 0x009B3D60
void GFxKeyboardState::SetKeyUp(int code, UByte ascii, GFxSpecialKeysState specialKeysState)
{
    if (static_cast<unsigned>(code) <= 0xe4)
    {
        int byteIndex = code >> 3;
        int scaled = byteIndex << 3;
        int bitIndex = code - scaled;
        Keymap[byteIndex] &= (UByte) ~(1 << bitIndex);
        KeyQueue.Put((short)code, ascii, 0, GFxEvent::KeyUp, specialKeysState);
    }
}

// FUNCTION: 0x009B3EE0
void GFxKeyboardState::UpdateListeners(short code, UByte ascii, UInt32 wcharCode)
{
    UPInt n = Listeners.size();
    for (UPInt i = 0; i < n; ++i)
    {
        GPtr<IListener> listener = Listeners[i];
        if (listener)
            listener->Update(code, ascii, wcharCode);
    }
}

// FUNCTION: 0x009B3F90
void GFxKeyboardState::CleanupListeners()
{
    for (SPInt i = (SPInt)Listeners.size() - 1; i >= 0; --i)
    {
        if (Listeners[i] == (IListener *)0)
            Listeners.remove(i);
    }
}

// FUNCTION: 0x009B4050
void GFxKeyboardState::AddListener(IListener *listener)
{
    CleanupListeners();
    for (UPInt i = 0, n = Listeners.size(); i < n; ++i)
    {
        if (Listeners[i] == listener)
            return;
    }
    Listeners.push_back(listener);
}
