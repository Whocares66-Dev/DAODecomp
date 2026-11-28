#ifndef INC_GDEBUG_H
#define INC_GDEBUG_H

#include "GTypes.h"
#include <stdarg.h>

class GDebug;

class GDebug
{
  public:
    enum MessageType
    {
        Message_Note,
        Message_Warning,
        Message_Error,
        Message_Assert
    };

    typedef void(GCDECL *MessageHandlerType)(MessageType msgType, const char *pformat, va_list argList);

    GEXPORT static void GCDECL Message(MessageType msgType, const char *pformat, ...);

    GEXPORT static void GCDECL SetMessageHandler(MessageHandlerType handler = 0);
};

#ifndef GFC_BUILD_DEBUG

#define GFC_DEBUG_BREAK ((void)0)
#define GASSERT(p) ((void)0)

#define GFC_DEBUG_OUTPUT(cond, msgtype, str) ((void)0)
#define GFC_DEBUG_OUTPUT1(cond, msgtype, str, p1) ((void)0)
#define GFC_DEBUG_OUTPUT2(cond, msgtype, str, p1, p2) ((void)0)
#define GFC_DEBUG_OUTPUT3(cond, msgtype, str, p1, p2, p3) ((void)0)
#define GFC_DEBUG_OUTPUT4(cond, msgtype, str, p1, p2, p3, p4) ((void)0)
#define GFC_DEBUG_OUTPUT5(cond, msgtype, str, p1, p2, p3, p4, p5) ((void)0)
#define GFC_DEBUG_OUTPUT6(cond, msgtype, str, p1, p2, p3, p4, p5, p6) ((void)0)

#define GFC_DEBUG_ASSERT(cond, str) ((void)0)
#define GFC_DEBUG_ASSERT1(cond, str, p1) ((void)0)
#define GFC_DEBUG_ASSERT2(cond, str, p1, p2) ((void)0)
#define GFC_DEBUG_ASSERT3(cond, str, p1, p2, p3) ((void)0)
#define GFC_DEBUG_ASSERT4(cond, str, p1, p2, p3, p4) ((void)0)
#define GFC_DEBUG_ASSERT5(cond, str, p1, p2, p3, p4, p5) ((void)0)
#define GFC_DEBUG_ASSERT6(cond, str, p1, p2, p3, p4, p5, p6) ((void)0)

#else

#define GFC_DEBUG_OUTPUT(cond, msgtype, str)                                                                           \
    do                                                                                                                 \
    {                                                                                                                  \
        if (cond)                                                                                                      \
            GDebug::Message(msgtype, str);                                                                             \
    } while (0)
#define GFC_DEBUG_OUTPUT1(cond, msgtype, str, p1)                                                                      \
    do                                                                                                                 \
    {                                                                                                                  \
        if (cond)                                                                                                      \
            GDebug::Message(msgtype, str, p1);                                                                         \
    } while (0)
#define GFC_DEBUG_OUTPUT2(cond, msgtype, str, p1, p2)                                                                  \
    do                                                                                                                 \
    {                                                                                                                  \
        if (cond)                                                                                                      \
            GDebug::Message(msgtype, str, p1, p2);                                                                     \
    } while (0)
#define GFC_DEBUG_OUTPUT3(cond, msgtype, str, p1, p2, p3)                                                              \
    do                                                                                                                 \
    {                                                                                                                  \
        if (cond)                                                                                                      \
            GDebug::Message(msgtype, str, p1, p2, p3);                                                                 \
    } while (0)
#define GFC_DEBUG_OUTPUT4(cond, msgtype, str, p1, p2, p3, p4)                                                          \
    do                                                                                                                 \
    {                                                                                                                  \
        if (cond)                                                                                                      \
            GDebug::Message(msgtype, str, p1, p2, p3, p4);                                                             \
    } while (0)
#define GFC_DEBUG_OUTPUT5(cond, msgtype, str, p1, p2, p3, p4, p5)                                                      \
    do                                                                                                                 \
    {                                                                                                                  \
        if (cond)                                                                                                      \
            GDebug::Message(msgtype, str, p1, p2, p3, p4, p5);                                                         \
    } while (0)
#define GFC_DEBUG_OUTPUT6(cond, msgtype, str, p1, p2, p3, p4, p5, p6)                                                  \
    do                                                                                                                 \
    {                                                                                                                  \
        if (cond)                                                                                                      \
            GDebug::Message(msgtype, str, p1, p2, p3, p4, p5, p6);                                                     \
    } while (0)

#if defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX)
#ifdef GFC_CPU_X86
#if defined(GFC_CC_GNU)
#define GFC_DEBUG_BREAK                                                                                                \
    do                                                                                                                 \
    {                                                                                                                  \
        GASM("int $3\n\t");                                                                                            \
    } while (0)
#else
#define GFC_DEBUG_BREAK                                                                                                \
    do                                                                                                                 \
    {                                                                                                                  \
        GASM int 3                                                                                                     \
    } while (0)
#endif
#else
#define GFC_DEBUG_BREAK                                                                                                \
    do                                                                                                                 \
    {                                                                                                                  \
        __debugbreak();                                                                                                \
    } while (0)
#endif

#elif defined(GFC_OS_XBOX360)
#define GFC_DEBUG_BREAK DebugBreak()

#elif defined(GFC_CPU_X86)
#define GFC_DEBUG_BREAK                                                                                                \
    do                                                                                                                 \
    {                                                                                                                  \
        GASM("int $3\n\t");                                                                                            \
    } while (0)
#else
#define GFC_DEBUG_BREAK                                                                                                \
    do                                                                                                                 \
    {                                                                                                                  \
        *((int *)0) = 1;                                                                                               \
    } while (0)
#endif

#define GASSERT(p)                                                                                                     \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(p))                                                                                                      \
        {                                                                                                              \
            GFC_DEBUG_BREAK;                                                                                           \
        }                                                                                                              \
    } while (0)

#define GFC_DEBUG_ASSERT(cond, str)                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(cond))                                                                                                   \
        {                                                                                                              \
            GDebug::Message(GDebug::Message_Assert, str);                                                              \
            GFC_DEBUG_BREAK;                                                                                           \
        }                                                                                                              \
    } while (0)
#define GFC_DEBUG_ASSERT1(cond, str, p1)                                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(cond))                                                                                                   \
        {                                                                                                              \
            GDebug::Message(GDebug::Message_Assert, str, p1);                                                          \
            GFC_DEBUG_BREAK;                                                                                           \
        }                                                                                                              \
    } while (0)
#define GFC_DEBUG_ASSERT2(cond, str, p1, p2)                                                                           \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(cond))                                                                                                   \
        {                                                                                                              \
            GDebug::Message(GDebug::Message_Assert, str, p1, p2);                                                      \
            GFC_DEBUG_BREAK;                                                                                           \
        }                                                                                                              \
    } while (0)
#define GFC_DEBUG_ASSERT3(cond, str, p1, p2, p3)                                                                       \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(cond))                                                                                                   \
        {                                                                                                              \
            GDebug::Message(GDebug::Message_Assert, str, p1, p2, p3);                                                  \
            GFC_DEBUG_BREAK;                                                                                           \
        }                                                                                                              \
    } while (0)
#define GFC_DEBUG_ASSERT4(cond, str, p1, p2, p3, p4)                                                                   \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(cond))                                                                                                   \
        {                                                                                                              \
            GDebug::Message(GDebug::Message_Assert, str, p1, p2, p3, p4);                                              \
            GFC_DEBUG_BREAK;                                                                                           \
        }                                                                                                              \
    } while (0)
#define GFC_DEBUG_ASSERT5(cond, str, p1, p2, p3, p4, p5)                                                               \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(cond))                                                                                                   \
        {                                                                                                              \
            GDebug::Message(GDebug::Message_Assert, str, p1, p2, p3, p4, p5);                                          \
            GFC_DEBUG_BREAK;                                                                                           \
        }                                                                                                              \
    } while (0)
#define GFC_DEBUG_ASSERT6(cond, str, p1, p2, p3, p4, p5, p6)                                                           \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(cond))                                                                                                   \
        {                                                                                                              \
            GDebug::Message(GDebug::Message_Assert, str, p1, p2, p3, p4, p5, p6);                                      \
            GFC_DEBUG_BREAK;                                                                                           \
        }                                                                                                              \
    } while (0)

#endif

#define GFC_DEBUG_WARNING(cond, str) GFC_DEBUG_OUTPUT(cond, GDebug::Message_Warning, str)
#define GFC_DEBUG_WARNING1(cond, str, p1) GFC_DEBUG_OUTPUT1(cond, GDebug::Message_Warning, str, p1)
#define GFC_DEBUG_WARNING2(cond, str, p1, p2) GFC_DEBUG_OUTPUT2(cond, GDebug::Message_Warning, str, p1, p2)
#define GFC_DEBUG_WARNING3(cond, str, p1, p2, p3) GFC_DEBUG_OUTPUT3(cond, GDebug::Message_Warning, str, p1, p2, p3)
#define GFC_DEBUG_WARNING4(cond, str, p1, p2, p3, p4)                                                                  \
    GFC_DEBUG_OUTPUT4(cond, GDebug::Message_Warning, str, p1, p2, p3, p4)
#define GFC_DEBUG_WARNING5(cond, str, p1, p2, p3, p4, p5)                                                              \
    GFC_DEBUG_OUTPUT5(cond, GDebug::Message_Warning, str, p1, p2, p3, p4, p5)
#define GFC_DEBUG_WARNING6(cond, str, p1, p2, p3, p4, p5, p6)                                                          \
    GFC_DEBUG_OUTPUT6(cond, GDebug::Message_Warning, str, p1, p2, p3, p4, p5, p6)

#define GFC_DEBUG_ERROR(cond, str) GFC_DEBUG_OUTPUT(cond, GDebug::Message_Error, str)
#define GFC_DEBUG_ERROR1(cond, str, p1) GFC_DEBUG_OUTPUT1(cond, GDebug::Message_Error, str, p1)
#define GFC_DEBUG_ERROR2(cond, str, p1, p2) GFC_DEBUG_OUTPUT2(cond, GDebug::Message_Error, str, p1, p2)
#define GFC_DEBUG_ERROR3(cond, str, p1, p2, p3) GFC_DEBUG_OUTPUT3(cond, GDebug::Message_Error, str, p1, p2, p3)
#define GFC_DEBUG_ERROR4(cond, str, p1, p2, p3, p4) GFC_DEBUG_OUTPUT4(cond, GDebug::Message_Error, str, p1, p2, p3, p4)
#define GFC_DEBUG_ERROR5(cond, str, p1, p2, p3, p4, p5)                                                                \
    GFC_DEBUG_OUTPUT5(cond, GDebug::Message_Error, str, p1, p2, p3, p4, p5)
#define GFC_DEBUG_ERROR6(cond, str, p1, p2, p3, p4, p5, p6)                                                            \
    GFC_DEBUG_OUTPUT6(cond, GDebug::Message_Error, str, p1, p2, p3, p4, p5, p6)

#define GFC_DEBUG_MESSAGE(cond, str) GFC_DEBUG_OUTPUT(cond, GDebug::Message_Note, str)
#define GFC_DEBUG_MESSAGE1(cond, str, p1) GFC_DEBUG_OUTPUT1(cond, GDebug::Message_Note, str, p1)
#define GFC_DEBUG_MESSAGE2(cond, str, p1, p2) GFC_DEBUG_OUTPUT2(cond, GDebug::Message_Note, str, p1, p2)
#define GFC_DEBUG_MESSAGE3(cond, str, p1, p2, p3) GFC_DEBUG_OUTPUT3(cond, GDebug::Message_Note, str, p1, p2, p3)
#define GFC_DEBUG_MESSAGE4(cond, str, p1, p2, p3, p4) GFC_DEBUG_OUTPUT4(cond, GDebug::Message_Note, str, p1, p2, p3, p4)
#define GFC_DEBUG_MESSAGE5(cond, str, p1, p2, p3, p4, p5)                                                              \
    GFC_DEBUG_OUTPUT5(cond, GDebug::Message_Note, str, p1, p2, p3, p4, p5)
#define GFC_DEBUG_MESSAGE6(cond, str, p1, p2, p3, p4, p5, p6)                                                          \
    GFC_DEBUG_OUTPUT6(cond, GDebug::Message_Note, str, p1, p2, p3, p4, p5, p6)

#define GFC_DEBUG_SINT(v) GFC_DEBUG_OUTPUT1(1, GDebug::Message_None, #v "(%d)", SInt(v))
#define GFC_DEBUG_UINT(v) GFC_DEBUG_OUTPUT1(1, GDebug::Message_None, #v "(%u)", UInt(v))
#define GFC_DEBUG_HEX(v) GFC_DEBUG_OUTPUT1(1, GDebug::Message_None, #v "(0x%X)", UInt(v))
#define GFC_DEBUG_FLOAT(v) GFC_DEBUG_OUTPUT1(1, GDebug::Message_None, #v "(%f)", Double(v))
#define GFC_DEBUG_DOUBLE(v) GFC_DEBUG_OUTPUT1(1, GDebug::Message_None, #v "(%f)", Double(v))
#define GFC_DEBUG_CHAR(v) GFC_DEBUG_OUTPUT1(1, GDebug::Message_None, #v "(%c)", char(v))
#define GFC_DEBUG_WCHAR(v) GFC_DEBUG_OUTPUT1(1, GDebug::Message_None, #v "(%C)", wchar_t(v))

#endif
