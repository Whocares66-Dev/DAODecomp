#pragma once
// GFxLog as the game has it: the SDK's class (GFxState at +0,
// GFxLogBase<GFxLog> at +0x14). Its vftable 0x00AF530C has the destructor and
// LogMessageVarg (0x0090CED0, which writes the formatted message to
// OutputDebugString). GFxLogBase<GFxLog>::LogError is out of line in the game
// (0x0090C4A0): the callers pass the GFxLogBase subobject (log + 0x14) as the
// first, cdecl argument.
#include "GFxLogBase.h"
#include "GFxState.h"
#include "gfx/GRefCount.h"

#include <windows.h>
#include <stdarg.h>
#include <stddef.h>

class GFxLog : public GFxState, public GFxLogBase<GFxLog> {
public:
  GFxLog() : GFxState(State_Log) {}
  virtual ~GFxLog() throw();
  virtual void LogMessageVarg(LogMessageType messageType, const char *pfmt,
                              va_list argList);

  inline void LogMessageByType(LogMessageType messageTypeArg,
                               const char *fmtArg, ...) {
    va_list argListVar;
    va_start(argListVar, fmtArg);
    LogMessageVarg(messageTypeArg, fmtArg, argListVar);
    va_end(argListVar);
  }

  GFxLog *GetLog() const { return const_cast<GFxLog *>(this); }
  bool IsLogNotNull() const { return true; }
};

GFXLOG_MESSAGE_FUNC(LogError, Log_Error)
GFXLOG_MESSAGE_FUNC(LogWarning, Log_Warning)
GFXLOG_MESSAGE_FUNC(LogMessage, Log_Message)

GFXLOG_MESSAGE_FUNC_COND(LogScriptError, IsVerboseActionErrors, Log_ScriptError)
GFXLOG_MESSAGE_FUNC_COND(LogScriptWarning, IsVerboseActionErrors,
                         Log_ScriptWarning)
GFXLOG_MESSAGE_FUNC(LogScriptMessage, Log_ScriptMessage)

GFXLOG_MESSAGE_FUNC_COND(LogParse, IsVerboseParse, Log_Parse)
GFXLOG_MESSAGE_FUNC_COND(LogParseShape, IsVerboseParseShape, Log_ParseShape)
GFXLOG_MESSAGE_FUNC_COND(LogParseMorphShape, IsVerboseParseMorphShape,
                         Log_ParseMorphShape)
GFXLOG_MESSAGE_FUNC_COND(LogParseAction, IsVerboseParseAction, Log_ParseAction)
GFXLOG_MESSAGE_FUNC_COND(LogAction, IsVerboseAction, Log_Action)

#include "GFxSharedState.h"
