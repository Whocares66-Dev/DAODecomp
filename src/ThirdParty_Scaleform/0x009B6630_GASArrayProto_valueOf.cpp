// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxArray.h"

// FUNCTION: 0x009B6630
void GASArrayProto::valueOf(const GASFnCall& fn)
{
    toString(fn);
}
