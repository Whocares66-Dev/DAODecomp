// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "stddef.h"
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x0094DB90
GFxInputEventsQueue::Entry *GFxInputEventsQueue::Append()
{
    if (Count == 100)
    {
        ++First;
        Count = 99;
        if (First == 100)
            First = 0;
    }
    UInt index = First + Count;
    if (index >= 100)
        index -= 100;
    ++Count;
    return &Entries[index];
}

// FUNCTION: 0x0094DBF0
void GFxInputEventsQueue::PushMouseMove(UInt index, const GPointF &pos)
{
    if (index < 4)
    {
        PendingMouseMask |= 1 << index;
        PendingMousePos[index].x = pos.x;
        PendingMousePos[index].y = pos.y;
    }
}

// FUNCTION: 0x0094DC30
void GFxInputEventsQueue::PushMouseButtons(UInt index, const GPointF &pos, UInt16 buttons, UInt8 flags)
{
    if (pos.x != GFC_MIN_FLOAT)
        PendingMouseMask &= ~(1u << index);

    Entry *entry = Append();
    static_cast<volatile Entry *>(entry)->Type = 0;
    static_cast<volatile Entry *>(entry)->Mouse.Index = UInt8(index);
    entry->Mouse.X = pos.x;
    entry->Mouse.Y = pos.y;
    entry->Mouse.Buttons = buttons;
    entry->Mouse.Flags = flags;
}

// FUNCTION: 0x0094DC90
void GFxInputEventsQueue::PushMouseWheel(SInt index, const GPointF &pos, UInt8 wheel)
{
    if (pos.x != GFC_MIN_FLOAT)
        PendingMouseMask &= ~(1 << index);

    Entry *entry = Append();
    entry->Type = 0;
    static_cast<volatile Entry *>(entry)->Mouse.Index = UInt8(index);
    entry->Mouse.X = pos.x;
    entry->Mouse.Y = pos.y;
    entry->Mouse.Wheel = wheel;
    entry->Mouse.Buttons = 0;
    entry->Mouse.Flags = 0x20;
}

// FUNCTION: 0x0094DCF0
void GFxInputEventsQueue::PushKey(UInt16 key, UInt8 ascii, UInt character, UInt8 down, GFxSpecialKeysState flags)
{
    volatile Entry *entry = Append();
    entry->Type = 1;
    entry->Key.KeyCode = key;
    entry->Key.AsciiCode = ascii;
    entry->Key.CharCode = character;
    entry->Key.Flags = flags.States;
    entry->Key.Down = down;
}

// FUNCTION: 0x0094DD30
GFxInputEventsQueue::Entry *GFxInputEventsQueue::Pop()
{
    if (Count == 0)
    {
        UInt i = 0;
        UInt mask = 1;
        const char *pos = reinterpret_cast<const char *>(&PendingMousePos) + offsetof(GPointF, y);
        do
        {
            if (PendingMouseMask & mask)
            {
                Entry *entry = Append();
                entry->Type = 0;
                entry->Mouse.Index = UInt8(i);
                entry->Mouse.X = *reinterpret_cast<const Float *>(pos - offsetof(GPointF, y));
                entry->Mouse.Y = *reinterpret_cast<const Float *>(pos);
                entry->Mouse.Buttons = 0;
                entry->Mouse.Flags = 0x40;
                PendingMouseMask &= ~mask;
            }
            ++i;
            pos += sizeof(GPointF);
            mask <<= 1;
        } while (i < 4);
        if (Count == 0)
            return 0;
    }
    UInt index = First++;
    --Count;
    if (First == 100)
        First = 0;
    return &Entries[index];
}

// FUNCTION: 0x0094DE70
void GFxInputEventsQueue::PushKeyDown(UInt16 key, UInt8 ascii, GFxSpecialKeysState flags)
{
    PushKey(key, ascii, 0, 1, flags);
}

// FUNCTION: 0x0094DE90
void GFxInputEventsQueue::PushKeyUp(UInt16 key, UInt8 ascii, GFxSpecialKeysState flags)
{
    PushKey(key, ascii, 0, 0, flags);
}

// From src/ThirdParty_Scaleform/0x0094DEB0_FUN_0094DEB0.cpp
// FUNCTION: 0x0094DEB0
void GFxInputEventsQueue::PushCharacter(UInt character)
{
    PushKey(0, 0, character, 1, 0);
}

// FUNCTION: 0x0094F0F0
GFxInputEventsQueue::GFxInputEventsQueue()
{
    First = 0;
    Count = 0;
    PendingMouseMask = 0;
}
