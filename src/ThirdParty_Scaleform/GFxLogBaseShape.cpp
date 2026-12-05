// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxStream.h"
#include "gfx/GFxLog.h"

// FUNCTION: 0x009470E0 GFxLogBase<GFxStream>::LogParseShape
template void GFxLogBase<GFxStream>::LogParseShape(const char *, ...) const;

// FUNCTION: 0x0094F110 GFxLogBase<GFxLog>::LogScriptError
template void GFxLogBase<GFxLog>::LogScriptError(const char *, ...) const;
