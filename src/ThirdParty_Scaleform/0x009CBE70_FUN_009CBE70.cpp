// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxValue.h"

void FUN_009CBE00(const GASFnCall& fn);

// Forwards a GASFnCall to FUN_009CBE00.
// FUNCTION: 0x009CBE70
void FUN_009CBE70(const GASFnCall& fn)
{
    FUN_009CBE00(fn);
}
