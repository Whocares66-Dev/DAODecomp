// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"

#pragma inline_depth(0)
GFxStream *EmitGFxLoadProcessGetStream(GFxLoadProcess *p)
{
    return p->GetStream();
}
#pragma inline_depth()

// FUNCTION: 0x00910170 GFxLoadProcess::GetStream
