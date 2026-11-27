// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxASString.h"

// FUNCTION: 0x0091F920 GASString::operator==
extern bool (GASString::*const CompareActionString)(const char*) const = &GASString::operator==;

// FUNCTION: 0x0091F970 GASString::AssignNode
extern void (GASString::*const AssignActionStringNode)(GASStringNode*) = &GASString::AssignNode;

// FUNCTION: 0x00929AF0 GASString::CompareBuiltIn_CaseCheck
extern bool (GASString::*const CompareActionBuiltin)(const GASString&, bool) const = &GASString::CompareBuiltIn_CaseCheck;

// FUNCTION: 0x0092F9C0 GASString::CompareBuiltIn_CaseInsensitive
extern bool (GASString::*const CompareActionBuiltinInsensitive)(const GASString&) const = &GASString::CompareBuiltIn_CaseInsensitive;
