#ifndef INC_GFXLOGBASE_H
#define INC_GFXLOGBASE_H

#include <stdarg.h>
#include "GRefCount.h"

class GFxLog;
class GFxLogConstants;
template <class Derived> class GFxLogBase;

#ifdef __GNUC__
#define GFXLOG_VAARG_ATTRIBUTE __attribute__((format(printf, 2, 3)))
#else
#define GFXLOG_VAARG_ATTRIBUTE
#endif

#ifdef GFC_OS_PS2
#define GFXLOG_INLINE
#else
#define GFXLOG_INLINE inline
#endif

#define GFXLOG_MESSAGE_FUNC_DECL(name, message_type)                                                                   \
    GFXLOG_INLINE void name(const char *pfmt, ...) const GFXLOG_VAARG_ATTRIBUTE;

#define GFXLOG_MESSAGE_FUNC(name, message_type)                                                                        \
    template <class Derived> GFXLOG_INLINE void GFxLogBase<Derived>::name(const char *pfmt, ...) const                 \
    {                                                                                                                  \
        va_list argList;                                                                                               \
        va_start(argList, pfmt);                                                                                       \
        const Derived *p = static_cast<const Derived *>(this);                                                         \
        GFxLog *plog = p->GetLog();                                                                                    \
        if (p->IsLogNotNull() || plog)                                                                                 \
            plog->LogMessageVarg(message_type, pfmt, argList);                                                         \
        va_end(argList);                                                                                               \
    }

#define GFXLOG_MESSAGE_FUNC_COND(name, cond_func, message_type)                                                        \
    template <class Derived> GFXLOG_INLINE void GFxLogBase<Derived>::name(const char *pfmt, ...) const                 \
    {                                                                                                                  \
        va_list argList;                                                                                               \
        va_start(argList, pfmt);                                                                                       \
        const Derived *p = static_cast<const Derived *>(this);                                                         \
        if (p->P_##cond_func())                                                                                        \
        {                                                                                                              \
            GFxLog *plog = p->GetLog();                                                                                \
            if (p->IsLogNotNull() || plog)                                                                             \
                plog->LogMessageVarg(message_type, pfmt, argList);                                                     \
        }                                                                                                              \
        va_end(argList);                                                                                               \
    }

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

template <class Derived> class GFxLogBase : public GFxLogConstants
{
  public:
    virtual ~GFxLogBase()
    {
    }

#ifdef GFC_DOM

    virtual bool IsVerboseParse() const
    {
        return 0;
    }
    virtual bool IsVerboseParseShape() const
    {
        return 0;
    }
    virtual bool IsVerboseParseMorphShape() const
    {
        return 0;
    }
    virtual bool IsVerboseParseAction() const
    {
        return 0;
    }
    virtual bool IsVerboseAction() const
    {
        return 0;
    }

    inline void LogError(const char *pfmt, ...);
    inline void LogWarning(const char *pfmt, ...);
    inline void LogMessage(const char *pfmt, ...);

    inline void LogParse(const char *pfmt, ...);
    inline void LogParseShape(const char *pfmt, ...);
    inline void LogParseMorphShape(const char *pfmt, ...);
    inline void LogParseAction(const char *pfmt, ...);

    inline void LogAction(const char *pfmt, ...);
    inline void LogScriptError(const char *pfmt, ...);
    inline void LogScriptWarning(const char *pfmt, ...);
    inline void LogScriptMessage(const char *pfmt, ...);
#endif

  protected:
#ifdef GFC_NO_FXPLAYER_VERBOSE_PARSE
    bool P_IsVerboseParse() const
    {
        return 0;
    }
    bool P_IsVerboseParseShape() const
    {
        return 0;
    }
    bool P_IsVerboseParseMorphShape() const
    {
        return 0;
    }
    bool P_IsVerboseParseAction() const
    {
        return 0;
    }
#else

    bool P_IsVerboseParse() const
    {
        return static_cast<const Derived *>(this)->IsVerboseParse();
    }

#ifdef GFC_NO_FXPLAYER_VERBOSE_PARSE_SHAPE
    bool P_IsVerboseParseShape() const
    {
        return 0;
    }
#else
    bool P_IsVerboseParseShape() const
    {
        return static_cast<const Derived *>(this)->IsVerboseParseShape();
    }
#endif

#ifdef GFC_NO_FXPLAYER_VERBOSE_PARSE_MORPHSHAPE
    bool P_IsVerboseParseMorphShape() const
    {
        return 0;
    }
#else
    bool P_IsVerboseParseMorphShape() const
    {
        return static_cast<const Derived *>(this)->IsVerboseParseMorphShape();
    }
#endif

#ifdef GFC_NO_FXPLAYER_VERBOSE_PARSE_ACTION
    bool P_IsVerboseParseAction() const
    {
        return 0;
    }
#else
    bool P_IsVerboseParseAction() const
    {
        return static_cast<const Derived *>(this)->IsVerboseParseAction();
    }
#endif

#endif

#ifdef GFC_NO_FXPLAYER_VERBOSE_ACTION
    bool P_IsVerboseAction() const
    {
        return 0;
    }
#else
    bool P_IsVerboseAction() const
    {
        return static_cast<const Derived *>(this)->IsVerboseAction();
    }
#endif

#ifdef GFC_NO_FXPLAYER_VERBOSE_ACTION
    bool P_IsVerboseActionErrors() const
    {
        return 1;
    }
#else
    bool P_IsVerboseActionErrors() const
    {
        return static_cast<const Derived *>(this)->IsVerboseActionErrors();
    }
#endif

    virtual bool IsVerboseActionErrors() const
    {
        return true;
    }

  public:
    bool IsLogNotNull() const
    {
        return 0;
    }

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

#endif
