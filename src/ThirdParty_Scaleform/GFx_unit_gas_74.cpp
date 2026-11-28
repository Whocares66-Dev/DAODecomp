// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMouse.h"

// From src/ThirdParty_Scaleform/0x009C0160_FUN_009C0160.cpp
// Installs the mouse listener, registers its native methods, and sets the cursor callback.
// FUNCTION: 0x009C0160
GASMouseCtorFunction::GASMouseCtorFunction(GASStringContext *context, GFxMovieRoot *movie)
    : GASCFunctionObject(&GASMouseCtorFunction::AddListener), SetCursorTypeFunc(0)
{
    movie->pASMouseListener = this;
    for (unsigned i = 0; StaticFunctionTable[i].Name; ++i)
    {
        SetConstMemberRaw(context, StaticFunctionTable[i].Name, GASValue(StaticFunctionTable[i].Function),
                          GASPropFlags::PropFlag_DontDelete | GASPropFlags::PropFlag_DontEnum |
                              GASPropFlags::PropFlag_ReadOnly);
    }
    SetCursorTypeFunc = GASValue(&GASMouseCtorFunction::SetCursorType).ToFunction(0);
}
