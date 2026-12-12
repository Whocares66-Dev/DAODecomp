#pragma once
// GFxLog has GFxState at +0 and GFxLogBase<GFxLog> at +0x14. The primary
// vftable at 0x00AF53B0 holds the deleting destructor (0x00510FE0) and
// LogMessageVarg (0x0090CED0). The secondary vftable is at 0x00AF53A4.
// GFxLogBase<GFxLog>'s own vftable at 0x00AF530C holds its scalar deleting
// destructor (0x00511010) and IsVerboseActionErrors (0x004137C0).
// GFxLogBase<GFxLog>::LogError (0x0090C4A0) takes the base subobject
// (log + 0x14) as its first cdecl argument.
#include "GFxLogBase.h"
#include "GFxState.h"
#include "gfx/GRefCount.h"

#include <windows.h>
#include <stdarg.h>
#include <stddef.h>

class GFxLog : public GFxState, public GFxLogBase<GFxLog>
{
  public:
    GFxLog() : GFxState(State_Log)
    {
    }
    virtual ~GFxLog()
    {
    }
    virtual void LogMessageVarg(LogMessageType messageType, const char *pfmt, va_list argList);

    inline void LogMessageByType(LogMessageType messageTypeArg, const char *fmtArg, ...)
    {
        va_list argListVar;
        va_start(argListVar, fmtArg);
        LogMessageVarg(messageTypeArg, fmtArg, argListVar);
        va_end(argListVar);
    }

    GFxLog *GetLog() const
    {
        return const_cast<GFxLog *>(this);
    }
    bool IsLogNotNull() const
    {
        return true;
    }
};

GFXLOG_MESSAGE_FUNC(LogError, Log_Error)
GFXLOG_MESSAGE_FUNC(LogWarning, Log_Warning)
GFXLOG_MESSAGE_FUNC(LogMessage, Log_Message)

GFXLOG_MESSAGE_FUNC_COND(LogScriptError, IsVerboseActionErrors, Log_ScriptError)
GFXLOG_MESSAGE_FUNC_COND(LogScriptWarning, IsVerboseActionErrors, Log_ScriptWarning)
GFXLOG_MESSAGE_FUNC(LogScriptMessage, Log_ScriptMessage)

GFXLOG_MESSAGE_FUNC_COND(LogParse, IsVerboseParse, Log_Parse)
GFXLOG_MESSAGE_FUNC_COND(LogParseShape, IsVerboseParseShape, Log_ParseShape)
GFXLOG_MESSAGE_FUNC_COND(LogParseMorphShape, IsVerboseParseMorphShape, Log_ParseMorphShape)
GFXLOG_MESSAGE_FUNC_COND(LogParseAction, IsVerboseParseAction, Log_ParseAction)
GFXLOG_MESSAGE_FUNC_COND(LogAction, IsVerboseAction, Log_Action)
