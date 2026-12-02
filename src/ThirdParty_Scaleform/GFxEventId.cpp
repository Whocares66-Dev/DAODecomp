// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// FUNCTION: 0x00930E00
GASBuiltinType GFxEventId::GetFunctionNameBuiltinType() const
{

    static GASBuiltinType functionTypes[Event_COUNT] = {
        GASBuiltin_INVALID,     GASBuiltin_onLoad,           GASBuiltin_onEnterFrame,   GASBuiltin_onUnload,
        GASBuiltin_onMouseMove, GASBuiltin_onMouseDown,      GASBuiltin_onMouseUp,      GASBuiltin_onKeyDown,
        GASBuiltin_onKeyUp,     GASBuiltin_onData,           GASBuiltin_ainitializea_,  GASBuiltin_onPress,
        GASBuiltin_onRelease,   GASBuiltin_onReleaseOutside, GASBuiltin_onRollOver,     GASBuiltin_onRollOut,
        GASBuiltin_onDragOver,  GASBuiltin_onDragOut,        GASBuiltin_akeyPressa_,    GASBuiltin_aconstructa_,

        GASBuiltin_onLoadStart, GASBuiltin_onLoadError,      GASBuiltin_onLoadProgress, GASBuiltin_onLoadInit,

        GASBuiltin_onSockClose, GASBuiltin_onSockConnect,    GASBuiltin_onSockData,     GASBuiltin_onSockXML,

        GASBuiltin_onXMLLoad,   GASBuiltin_onXMLData,

    };
    GASSERT(GetEventsCount() == 1);
    UInt idxVar;
    if (Id >= Event_Invalid && Id <= Event_LastCombined)
        idxVar = GBitsUtil::BitCount32(Id);
    else
        idxVar = (Id - Event_NextAfterCombined) + 20;
    GASSERT(idxVar > Event_Invalid && idxVar < Event_COUNT);

    if (idxVar > Event_Invalid && idxVar < Event_COUNT)
        return functionTypes[idxVar];
    return GASBuiltin_unknown_;
}

// FUNCTION: 0x00930FB0
GASString GFxEventId::GetFunctionName(GASStringContext *scArg) const
{
    return scArg->GetBuiltin(GetFunctionNameBuiltinType());
}

// FUNCTION: 0x00930FD0
int GFxEventId::ConvertToButtonKeyCode() const
{
    int kcVar = 0;

    switch (KeyCode)
    {
    case GFxKey::Left:
        kcVar = 1;
        break;
    case GFxKey::Right:
        kcVar = 2;
        break;
    case GFxKey::Home:
        kcVar = 3;
        break;
    case GFxKey::End:
        kcVar = 4;
        break;
    case GFxKey::Insert:
        kcVar = 5;
        break;
    case GFxKey::Delete:
        kcVar = 6;
        break;
    case GFxKey::Backspace:
        kcVar = 8;
        break;
    case GFxKey::Return:
        kcVar = 13;
        break;
    case GFxKey::Up:
        kcVar = 14;
        break;
    case GFxKey::Down:
        kcVar = 15;
        break;
    case GFxKey::PageUp:
        kcVar = 16;
        break;
    case GFxKey::PageDown:
        kcVar = 17;
        break;
    case GFxKey::Tab:
        kcVar = 18;
        break;
    case GFxKey::Escape:
        kcVar = 19;
        break;
    default:
        if (AsciiCode >= 32)
            kcVar = AsciiCode;
    }
    return kcVar;
}

// FUNCTION: 0x0097B6A0 GBitsUtil::Cardinality<unsigned long>
template UInt8 GBitsUtil::Cardinality<UInt32>(UInt32);
