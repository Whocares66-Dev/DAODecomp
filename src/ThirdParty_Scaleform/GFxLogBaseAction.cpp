// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFunction.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxLog.h"

template GFxLogBase<GASFnCall>::~GFxLogBase();
template GFxLogBase<GFxActionLogger>::~GFxLogBase();

// FUNCTION: 0x00931790 GFxLogBase<GASFnCall>::`scalar deleting destructor'
// FUNCTION: 0x00933BE0 GFxLogBase<GASFnCall>::LogScriptMessage
template void GFxLogBase<GASFnCall>::LogScriptMessage(const char *, ...) const;

// FUNCTION: 0x00933C40 GFxLogBase<GASEnvironment>::LogError
template void GFxLogBase<GASEnvironment>::LogError(const char *, ...) const;

// FUNCTION: 0x00933C70 GFxLogBase<GASEnvironment>::LogAction
template void GFxLogBase<GASEnvironment>::LogAction(const char *, ...) const;

// FUNCTION: 0x00933CB0 GFxLogBase<GFxStream>::LogParseAction
template void GFxLogBase<GFxStream>::LogParseAction(const char *, ...) const;

// FUNCTION: 0x00933CF0 GFxLogBase<GFxLoadProcess>::LogParseAction
template void GFxLogBase<GFxLoadProcess>::LogParseAction(const char *, ...) const;

// FUNCTION: 0x00934020 GFxLogBase<GFxActionLogger>::`scalar deleting destructor'
