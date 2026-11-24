// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
// SW1: no checked function is left in this unit. GFxObject_GetRectangleProperties (0x009A5F20) is a static
// helper called with a register convention (eax, ecx, edx); it only compiles to those bytes when a caller
// in the same unit (GASRectangleProto::containsRectangle, 0x009A6C40, which needs the split
// GASFnCall::CheckThisPtr) is present. Open function, see dev/2026-11-24-cluster-SW1.md.
#include "gfx/GRefCount.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxRectangle.h"
