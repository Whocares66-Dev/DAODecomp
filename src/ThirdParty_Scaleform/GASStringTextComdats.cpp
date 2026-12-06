// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxASString.h"

bool (GASString::*CompareActionString())(const char *) const;

bool (GASString::*CompareActionBuiltin())(const GASString &, bool) const;

// FUNCTION: 0x0092F920 GASString::operator<
bool (GASString::*EmitActionStringLess())(const GASString &) const
{
    return &GASString::operator<;
}

// FUNCTION: 0x0092F970 GASString::operator>
bool (GASString::*EmitActionStringGreater())(const GASString &) const
{
    return &GASString::operator>;
}

// FUNCTION: 0x0092F9C0 GASString::CompareBuiltIn_CaseInsensitive
bool (GASString::*CompareActionBuiltinInsensitive())(const GASString &) const
{
    return &GASString::CompareBuiltIn_CaseInsensitive;
}
