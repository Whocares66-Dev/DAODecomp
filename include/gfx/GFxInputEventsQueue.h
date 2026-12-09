#pragma once

#include "GTypes2DF.h"

class GFxSpecialKeysState;

// GFxMovieRoot+0xF8, 0x7FC bytes. The ring holds 100 20-byte records.
// Mouse motion is coalesced by index until the next dequeue.
class GFxInputEventsQueue
{
  public:
    struct Entry
    {
        enum
        {
            MouseEvent,
            KeyEvent
        };
        enum
        {
            MouseWheel = 0x20,
            MouseMove = 0x40,
            MouseButtonUp = 0x80
        };

        struct MouseData
        {
            Float X, Y;
            UInt16 Buttons;
            SInt8 Wheel;
            UInt8 Flags;
            UInt8 Index;

            bool IsButtonUp() const
            {
                return !(Flags & MouseMove) && (Flags & MouseButtonUp) && Buttons != 0;
            }
            bool IsButtonDown() const
            {
                return !(Flags & (MouseMove | MouseButtonUp)) && Buttons != 0;
            }
        };
        struct KeyData
        {
            UInt CharCode;
            UInt16 KeyCode;
            UInt8 AsciiCode;
            UInt8 Flags;
            UInt8 Down;
        };

        UInt Type;
        union {
            MouseData Mouse;
            KeyData Key;
        };
    };

  private:
    Entry Entries[100];
    UInt First;
    UInt Count;
    GPointF PendingMousePos[4];
    UInt PendingMouseMask;

    Entry *Append(); // 0x0094DB90

  public:
    GFxInputEventsQueue(); // 0x0094F0F0
    bool IsEmpty() const
    {
        return Count == 0 && PendingMouseMask == 0;
    }

    void PushMouseMove(UInt index, const GPointF &pos); // 0x0094DBF0
    void PushMouseButtons(UInt index, const GPointF &pos, UInt16 buttons,
                          UInt8 flags); // 0x0094DC30
    void PushMouseWheel(SInt index, const GPointF &pos,
                        SInt wheel); // 0x0094DC90
    void PushKey(UInt16 key, UInt8 ascii, UInt character, UInt8 down,
                 GFxSpecialKeysState flags); // 0x0094DCF0
    Entry *Pop();                            // 0x0094DD30
    void PushKeyDown(UInt16 key, UInt8 ascii,
                     GFxSpecialKeysState flags); // 0x0094DE70
    void PushKeyUp(UInt16 key, UInt8 ascii,
                   GFxSpecialKeysState flags); // 0x0094DE90
    void PushCharacter(UInt character);        // 0x0094DEB0
};
