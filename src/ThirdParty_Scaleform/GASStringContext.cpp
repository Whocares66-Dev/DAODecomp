// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// FUNCTION: 0x0091FA80 GASStringContext::CreateConstString
extern GASString (GASStringContext::*const MakeContextConstant)(
    const char *) const = &GASStringContext::CreateConstString;

// FUNCTION: 0x0092A6D0 GASStringContext::CompareConstString_CaseCheck
extern bool (GASStringContext::*const CompareContextConstant)(const GASString &,
                                                              const char *) =
    &GASStringContext::CompareConstString_CaseCheck;

// FUNCTION: 0x0092FD40 GASStringContext::CreateString
extern GASString (GASStringContext::*const MakeContextString)(
    const char *) const = &GASStringContext::CreateString;
