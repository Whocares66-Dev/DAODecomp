#ifndef INC_GFXLOG_H
#define INC_GFXLOG_H

#include "GRefCount.h"

#include "GFxLoader.h"

class GFxLog;
class GFxLogConstants;
template<class Derived>
class GFxLogBase;

#include "GFxLogBase.h"

class GFxLog : public GFxState, public GFxLogBase<GFxLog>
{
    public:
    GFxLog() : GFxState(State_Log) { }
    virtual ~GFxLog () { }

    virtual void LogMessageVarg(LogMessageType messageType, const char* pfmt, va_list argList);

    inline void LogMessageByType(LogMessageType messageTypeArg, const char* fmtArg, ...)
    {
        va_list argListVar; va_start(argListVar, fmtArg);
        LogMessageVarg(messageTypeArg, fmtArg, argListVar);
        va_end(argListVar);
    }

    GFxLog* GetLog() const { return const_cast<GFxLog*>(this); }
    bool IsLogNotNull() const { return 1; }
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

inline void GFxSharedState::SetLog(GFxLog *logArg)
{
    SetState(GFxState::State_Log, logArg);
}
inline GPtr<GFxLog> GFxSharedState::GetLog() const
{
    return *(GFxLog*)GetStateAddRef(GFxState::State_Log);
}

#endif
