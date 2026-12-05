// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxASString.h"

// FUNCTION: 0x0091F920 GASString::operator==
bool (GASString::*CompareActionString())(const char *) const
{
    return &GASString::operator==;
}

// FUNCTION: 0x0091F970 GASString::AssignNode
void (GASString::*AssignActionStringNode())(GASStringNode *)
{
    return &GASString::AssignNode;
}

// FUNCTION: 0x00929AF0 GASString::CompareBuiltIn_CaseCheck
bool (GASString::*CompareActionBuiltin())(const GASString &, bool) const
{
    return &GASString::CompareBuiltIn_CaseCheck;
}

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
