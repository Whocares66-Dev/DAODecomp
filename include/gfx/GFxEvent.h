#ifndef INC_GFXEVENT_H
#define INC_GFXEVENT_H

#include "GTypes.h"
#include "GRefCount.h"
#include "GTLTypes.h"

#include <stdlib.h>
#include <string.h>

class GFxKey;
class GFxEvent;
class GFxMouseEvent;
class GFxKeyEvent;
class GFxCharEvent;
class GFxKeyboardState;
class GFxSceneEvent;

class GASStringContext;

class GFxKey
{
  public:
    enum Code
    {
        VoidSymbol = 0,

        A = 65,
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        Num0 = 48,
        Num1,
        Num2,
        Num3,
        Num4,
        Num5,
        Num6,
        Num7,
        Num8,
        Num9,

        KP_0 = 96,
        KP_1,
        KP_2,
        KP_3,
        KP_4,
        KP_5,
        KP_6,
        KP_7,
        KP_8,
        KP_9,
        KP_Multiply,
        KP_Add,
        KP_Enter,
        KP_Subtract,
        KP_Decimal,
        KP_Divide,

        F1 = 112,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        F13,
        F14,
        F15,

        Backspace = 8,
        Tab,
        Clear = 12,
        Return,
        Shift = 16,
        Control,
        Alt,
        Pause,
        CapsLock = 20,
        Escape = 27,
        Space = 32,
        PageUp,
        PageDown,
        End = 35,
        Home,
        Left,
        Up,
        Right,
        Down,
        Insert = 45,
        Delete,
        Help,
        NumLock = 144,
        ScrollLock = 145,

        Semicolon = 186,
        Equal = 187,
        Comma = 188,
        Minus = 189,
        Period = 190,
        Slash = 191,
        Bar = 192,
        BracketLeft = 219,
        Backslash = 220,
        BracketRight = 221,
        Quote = 222,

        KeyCount = 224
    };
};

#ifdef GFC_BUILD_DEBUG
#define GFC_DEBUG_EXPR(arg) arg
#else
#define GFC_DEBUG_EXPR(arg)
#endif

class GFxSpecialKeysState
{
  public:
    enum
    {
        Key_ShiftPressed = 0x01,
        Key_CtrlPressed = 0x02,
        Key_AltPressed = 0x04,
        Key_CapsToggled = 0x08,
        Key_NumToggled = 0x10,
        Key_ScrollToggled = 0x20,

        Initialized_Bit = 0x80,
        Initialized_Mask = 0xFF
    };
    UInt8 States;

    GFxSpecialKeysState() : States(0)
    {
    }
    GFxSpecialKeysState(UInt8 stArg) : States(UInt8(stArg | Initialized_Bit))
    {
    }

    void Reset()
    {
        States = 0;
    }

    bool IsShiftPressed() const
    {
        return (States & Key_ShiftPressed) != 0;
    }
    bool IsCtrlPressed() const
    {
        return (States & Key_CtrlPressed) != 0;
    }
    bool IsAltPressed() const
    {
        return (States & Key_AltPressed) != 0;
    }
    bool IsCapsToggled() const
    {
        return (States & Key_CapsToggled) != 0;
    }
    bool IsNumToggled() const
    {
        return (States & Key_NumToggled) != 0;
    }
    bool IsScrollToggled() const
    {
        return (States & Key_ScrollToggled) != 0;
    }

    void SetShiftPressed(bool vArg = true)
    {
        (vArg) ? States |= Key_ShiftPressed : States &= ~Key_ShiftPressed;
    }
    void SetCtrlPressed(bool vArg = true)
    {
        (vArg) ? States |= Key_CtrlPressed : States &= ~Key_CtrlPressed;
    }
    void SetAltPressed(bool vArg = true)
    {
        (vArg) ? States |= Key_AltPressed : States &= ~Key_AltPressed;
    }
    void SetCapsToggled(bool vArg = true)
    {
        (vArg) ? States |= Key_CapsToggled : States &= ~Key_CapsToggled;
    }
    void SetNumToggled(bool vArg = true)
    {
        (vArg) ? States |= Key_NumToggled : States &= ~Key_NumToggled;
    }
    void SetScrollToggled(bool vArg = true)
    {
        (vArg) ? States |= Key_ScrollToggled : States &= ~Key_ScrollToggled;
    }

    bool IsInitialized() const
    {
        return (States & Initialized_Mask) != 0;
    }
};

class GFxEvent
{
  public:
    enum EventType
    {
        None,

        MouseMove,
        MouseDown,
        MouseUp,
        MouseWheel,
        KeyDown,
        KeyUp,
        SceneResize,
        SetFocus,
        KillFocus,

        DoShowMouse,
        DoHideMouse,
        DoSetMouseCursor,

        CharEvent,
        IMEEvent
    };

    EventType Type;

    GFxSpecialKeysState SpecialKeysState;

    GFC_DEBUG_EXPR(UInt EventClassSize);

    GFxEvent(EventType eventTypeArg = None)
    {
        Type = eventTypeArg;
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxEvent));
    }
    GFxEvent(EventType eventTypeArg, GFxSpecialKeysState specialKeysStateArg)
    {
        Type = eventTypeArg;
        SpecialKeysState = specialKeysStateArg;
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxEvent));
    }
};

class GFxMouseEvent : public GFxEvent
{
  public:
    Float x, y;
    Float ScrollDelta;
    UInt Button;
    UInt MouseIndex;

    GFxMouseEvent() : GFxEvent()
    {
        Button = 0;
        x = 0;
        y = 0;
        ScrollDelta = 0.0f;
        MouseIndex = 0;
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxMouseEvent));
    }

    GFxMouseEvent(EventType eventTypeArg, UInt buttonArg, Float xposArg, Float yposArg, Float scrollValArg = 0.0f,
                  UInt mouseIdxArg = 0)
        : GFxEvent(eventTypeArg)
    {
        Button = buttonArg;
        x = xposArg;
        y = yposArg;
        ScrollDelta = scrollValArg;
        MouseIndex = mouseIdxArg;
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxMouseEvent));
    }
};

class GFxMouseCursorEvent : public GFxEvent
{
  public:
    enum CursorShapeType
    {
        ARROW = 0,
        HAND = 1,
        IBEAM = 2
    };
    UInt CursorShape;
    // 16 bytes in the exe: 0x009BF6E0 builds the event on its stack with Type 0xC
    // (DoSetMouseCursor) at +0, SpecialKeysState 0 at +4, its cursor argument at
    // +8 and its mouse index argument at +0xC, and passes it to the movie's user
    // event handler.
    UInt MouseIndex;

    GFxMouseCursorEvent() : GFxEvent(GFxEvent::DoSetMouseCursor), CursorShape(HAND)
    {
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxMouseCursorEvent));
    }
    GFxMouseCursorEvent(UInt cursorShapeArg) : GFxEvent(GFxEvent::DoSetMouseCursor), CursorShape(cursorShapeArg)
    {
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxMouseCursorEvent));
    }
    GFxMouseCursorEvent(CursorShapeType cursorShapeArg, UInt mouseIndexArg)
        : GFxEvent(GFxEvent::DoSetMouseCursor), CursorShape(cursorShapeArg), MouseIndex(mouseIndexArg)
    {
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxMouseCursorEvent));
    }
};

class GFxKeyEvent : public GFxEvent
{
  public:
    GFxKey::Code KeyCode;

    UByte AsciiCode;
    UInt WcharCode;

    GFxKeyEvent(EventType eventTypeArg = None, GFxKey::Code codeArg = GFxKey::VoidSymbol, UByte asciiCodeArg = 0,
                UInt32 wcharCodeArg = 0)
        : GFxEvent(eventTypeArg), KeyCode(codeArg), AsciiCode(asciiCodeArg), WcharCode(wcharCodeArg)
    {
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxKeyEvent));
    }
};

class GFxCharEvent : public GFxEvent
{
  public:
    UInt32 WcharCode;

    GFxCharEvent(UInt32 wcharCodeArg) : GFxEvent(CharEvent), WcharCode(wcharCodeArg)
    {
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxCharEvent));
    }
};

class GFxKeyboardState : public GRefCountBase<GFxKeyboardState>
{
  public:
    class IListener : public GRefCountBase<IListener>
    {
      public:
        virtual void OnKeyDown(GASStringContext *scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
        {
            GUNUSED4(scArg, codeArg, asciiArg, wcharCodeArg);
        }
        virtual void OnKeyUp(GASStringContext *scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
        {
            GUNUSED4(scArg, codeArg, asciiArg, wcharCodeArg);
        }
        virtual void Update(int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
        {
            GUNUSED3(codeArg, asciiArg, wcharCodeArg);
        }
    };

  protected:
    class KeyQueue
    {
      private:
        enum
        {
            KeyQueueSize = 100
        };
        struct KeyRecord
        {
            UInt32 wcharCode;
            short code;
            GFxEvent::EventType event;
            UByte ascii;
            GFxSpecialKeysState specialKeysState;
        } Buffer[KeyQueueSize];
        unsigned PutIdx;
        unsigned GetIdx;
        unsigned Count;

      public:
        KeyQueue();

        void Put(short code, UByte ascii, UInt32 wcharCode, GFxEvent::EventType event,
                 GFxSpecialKeysState specialKeysState = 0);
        bool Get(short *code, UByte *ascii, UInt32 *wcharCode, GFxEvent::EventType *event,
                 GFxSpecialKeysState *specialKeysState = 0);

        GINLINE bool IsEmpty() const
        {
            return Count == 0;
        }

        void ResetState();

    } KeyQueue;

    UByte Keymap[GFxKey::KeyCount / 8 + 1];
    bool Toggled[3];
    GTL::garray<GWeakPtr<IListener> > Listeners;

  public:
    GFxKeyboardState();

    bool IsKeyDown(int code) const;
    bool IsKeyToggled(int code) const;
    void SetKeyToggled(int code, bool toggle);
    void SetKeyDown(int code, UByte ascii, GFxSpecialKeysState specialKeysState = 0);
    void SetKeyUp(int code, UByte ascii, GFxSpecialKeysState specialKeysState = 0);
    void SetChar(UInt32 wcharCode);

    bool IsQueueEmpty() const
    {
        return KeyQueue.IsEmpty();
    }
    bool GetQueueEntry(short *code, UByte *ascii, UInt32 *wcharCode, GFxEvent::EventType *event,
                       GFxSpecialKeysState *specialKeysState = 0);

    void CleanupListeners();
    void AddListener(IListener *listener);
    void RemoveListener(IListener *listener);

    void NotifyListeners(GASStringContext *psc, short code, UByte ascii, UInt32 wcharCode, GFxEvent::EventType event);
    void UpdateListeners(short code, UByte ascii, UInt32 wcharCode);

    void ResetState();
};

class GFxSceneEvent : public GFxEvent
{
  public:
    SInt Width, Height;

    GFxSceneEvent() : GFxEvent()
    {
        Width = Height = 0;
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxSceneEvent));
    }
    GFxSceneEvent(EventType eventTypeArg, SInt wArg, SInt hArg) : GFxEvent(eventTypeArg)
    {
        Width = wArg;
        Height = hArg;
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxSceneEvent));
    }
};

class GFxIMEEvent : public GFxEvent
{
  public:
    enum IMEEventType
    {
        IME_Default,
        IME_PreProcessKeyboard
    } IMEEvtType;

    GFxIMEEvent(IMEEventType tArg = IME_Default) : GFxEvent(IMEEvent), IMEEvtType(tArg)
    {
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxIMEEvent));
    }
};

class GFxIMEWin32Event : public GFxIMEEvent
{
  public:
    UInt Message;
    UPInt WParam;
    UPInt LParam;
    UPInt hWND;
    int Options;

    GFxIMEWin32Event(IMEEventType tArg = IME_Default)
        : GFxIMEEvent(tArg), Message(0), WParam(0), LParam(0), hWND(0), Options(0)
    {
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxIMEWin32Event));
    }
    GFxIMEWin32Event(IMEEventType tArg, UPInt hwndArg, UInt win32msgArg, UPInt wpArg, UPInt lpArg, int optionsArg = 0)
        : GFxIMEEvent(tArg), Message(win32msgArg), WParam(wpArg), LParam(lpArg), hWND(hwndArg), Options(optionsArg)
    {
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxIMEWin32Event));
    }
};

class GFxIMEXBox360Event : public GFxIMEEvent
{
  public:
    int Key;

    GFxIMEXBox360Event(IMEEventType tArg = IME_Default, int keyArg = 0) : GFxIMEEvent(tArg), Key(keyArg)
    {
        GFC_DEBUG_EXPR(EventClassSize = sizeof(GFxIMEXBox360Event));
    }
};

class GFxSetFocusEvent : public GFxEvent
{
  public:
    GFxSetFocusEvent(GFxSpecialKeysState specialKeysStateArg) : GFxEvent(SetFocus, specialKeysStateArg)
    {
    }
};

#endif
