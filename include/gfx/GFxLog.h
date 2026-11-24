#ifndef INC_GFXLOG_H
#define INC_GFXLOG_H

#include "GRefCount.h"

#include "GFxLoader.h"

class GFxLog;
class GFxLogConstants;
template<class Derived>
class GFxLogBase;

#ifdef __GNUC__
#define GFXLOG_VAARG_ATTRIBUTE __attribute__((format (printf, 2, 3)))
#else
#define GFXLOG_VAARG_ATTRIBUTE
#endif

#ifdef GFC_OS_PS2
#define GFXLOG_INLINE
#else
#define GFXLOG_INLINE inline
#endif

#define GFXLOG_MESSAGE_FUNC_DECL(name, message_type) GFXLOG_INLINE void name(const char* pfmt, ...) const GFXLOG_VAARG_ATTRIBUTE;

#define GFXLOG_MESSAGE_FUNC(name, message_type) \
template <class Derived> \
GFXLOG_INLINE void GFxLogBase<Derived>::name(const char* pfmt, ...) const \
{ va_list argList; va_start(argList, pfmt); \
    Derived* p = (Derived*)this; \
    GFxLog *plog = p->GetLog(); \
    if (p->IsLogNotNull() || plog) plog->LogMessageVarg(message_type, pfmt, argList); \
    va_end(argList); }

#define GFXLOG_MESSAGE_FUNC_COND(name, cond_func, message_type) \
template <class Derived> \
GFXLOG_INLINE void GFxLogBase<Derived>::name(const char* pfmt, ...) const \
{ va_list argList; va_start(argList, pfmt); \
    Derived* p = (Derived*)this; \
    if (p->P_##cond_func()) { \
        GFxLog *plog = p->GetLog(); \
        if (p->IsLogNotNull() || plog) plog->LogMessageVarg(message_type, pfmt, argList); } \
    va_end(argList); }

class GFxLogConstants
{
    public:

    enum LogMessageType
    {

        Log_Channel_General = 0x10,
        Log_Channel_Script = 0x20,
        Log_Channel_Parse = 0x30,
        Log_Channel_Action = 0x40,
        Log_Channel_Debug = 0x50,
        Log_Channel_Mask = 0xF0,

        Log_MessageType_Error = 0,
        Log_MessageType_Warning = 1,
        Log_MessageType_Message = 2,

        Log_Error = Log_Channel_General | Log_MessageType_Error,
        Log_Warning = Log_Channel_General | Log_MessageType_Warning,
        Log_Message = Log_Channel_General | Log_MessageType_Message,

        Log_ScriptError = Log_Channel_Script | Log_MessageType_Error,
        Log_ScriptWarning = Log_Channel_Script | Log_MessageType_Warning,
        Log_ScriptMessage = Log_Channel_Script | Log_MessageType_Message,

        Log_Parse = Log_Channel_Parse | 0,
        Log_ParseShape = Log_Channel_Parse | 1,
        Log_ParseMorphShape = Log_Channel_Parse | 2,
        Log_ParseAction = Log_Channel_Parse | 3,

        Log_Action = Log_Channel_Action | 0,

    };
};

template<class Derived>
class GFxLogBase : public GFxLogConstants
{
    public:
    virtual ~GFxLogBase () { }

#ifdef GFC_DOM

    virtual bool IsVerboseParse() const { return 0; }
    virtual bool IsVerboseParseShape() const { return 0; }
    virtual bool IsVerboseParseMorphShape() const { return 0; }
    virtual bool IsVerboseParseAction() const { return 0; }
    virtual bool IsVerboseAction() const { return 0; }

    inline void LogError(const char* pfmt, ...);
    inline void LogWarning(const char* pfmt, ...);
    inline void LogMessage(const char* pfmt, ...);

    inline void LogParse(const char* pfmt, ...);
    inline void LogParseShape(const char* pfmt, ...);
    inline void LogParseMorphShape(const char* pfmt, ...);
    inline void LogParseAction(const char* pfmt, ...);

    inline void LogAction(const char* pfmt, ...);
    inline void LogScriptError(const char* pfmt, ...);
    inline void LogScriptWarning(const char* pfmt, ...);
    inline void LogScriptMessage(const char* pfmt, ...);
#endif

    protected:
#ifdef GFC_NO_FXPLAYER_VERBOSE_PARSE
    bool P_IsVerboseParse() const { return 0; }
    bool P_IsVerboseParseShape() const { return 0; }
    bool P_IsVerboseParseMorphShape() const { return 0; }
    bool P_IsVerboseParseAction() const { return 0; }
#else

    bool P_IsVerboseParse() const { return ((Derived*)this)->IsVerboseParse(); }

#ifdef GFC_NO_FXPLAYER_VERBOSE_PARSE_SHAPE
    bool P_IsVerboseParseShape() const { return 0; }
#else
    bool P_IsVerboseParseShape() const { return ((Derived*)this)->IsVerboseParseShape(); }
#endif

#ifdef GFC_NO_FXPLAYER_VERBOSE_PARSE_MORPHSHAPE
    bool P_IsVerboseParseMorphShape() const { return 0; }
#else
    bool P_IsVerboseParseMorphShape() const { return ((Derived*)this)->IsVerboseParseMorphShape(); }
#endif

#ifdef GFC_NO_FXPLAYER_VERBOSE_PARSE_ACTION
    bool P_IsVerboseParseAction() const { return 0; }
#else
    bool P_IsVerboseParseAction() const { return ((Derived*)this)->IsVerboseParseAction(); }
#endif

#endif

#ifdef GFC_NO_FXPLAYER_VERBOSE_ACTION
    bool P_IsVerboseAction() const { return 0; }
#else
    bool P_IsVerboseAction() const { return ((Derived*)this)->IsVerboseAction(); }
#endif

#ifdef GFC_NO_FXPLAYER_VERBOSE_ACTION
    bool P_IsVerboseActionErrors() const { return 1; }
#else
    bool P_IsVerboseActionErrors() const { return ((Derived*)this)->IsVerboseActionErrors(); }
#endif

    virtual bool IsVerboseActionErrors() const { return true; }

    public:

    bool IsLogNotNull() const { return 0; }

    GFXLOG_MESSAGE_FUNC_DECL(LogError, Log_Error)
    GFXLOG_MESSAGE_FUNC_DECL(LogWarning, Log_Warning)
    GFXLOG_MESSAGE_FUNC_DECL(LogMessage, Log_Message)

    GFXLOG_MESSAGE_FUNC_DECL(LogParse, Log_Parse)
    GFXLOG_MESSAGE_FUNC_DECL(LogParseShape, Log_ParseShape)
    GFXLOG_MESSAGE_FUNC_DECL(LogParseMorphShape, Log_ParseMorphShape)
    GFXLOG_MESSAGE_FUNC_DECL(LogParseAction, Log_ParseAction)

    GFXLOG_MESSAGE_FUNC_DECL(LogAction, Log_Action)
    GFXLOG_MESSAGE_FUNC_DECL(LogScriptError, Log_ScriptError)
    GFXLOG_MESSAGE_FUNC_DECL(LogScriptWarning, Log_ScriptWarning)
    GFXLOG_MESSAGE_FUNC_DECL(LogScriptMessage, Log_ScriptMessage)

};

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
