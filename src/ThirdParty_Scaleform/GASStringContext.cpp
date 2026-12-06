// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

GASString (GASStringContext::*MakeContextConstant())(const char *) const;

// FUNCTION: 0x0092FD40 GASStringContext::CreateString
GASString (GASStringContext::*MakeContextString())(const char *) const
{
    return &GASStringContext::CreateString;
}
