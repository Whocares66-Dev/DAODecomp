// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// FUNCTION: 0x0091FA80 GASStringContext::CreateConstString
GASString (GASStringContext::*MakeContextConstant())(const char *) const
{
    return &GASStringContext::CreateConstString;
}

// FUNCTION: 0x0092A6D0 GASStringContext::CompareConstString_CaseCheck
bool (GASStringContext::*CompareContextConstant())(const GASString &, const char *)
{
    return &GASStringContext::CompareConstString_CaseCheck;
}

// FUNCTION: 0x0092FD40 GASStringContext::CreateString
GASString (GASStringContext::*MakeContextString())(const char *) const
{
    return &GASStringContext::CreateString;
}
