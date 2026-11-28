#ifndef INC_GTYPES_H
#define INC_GTYPES_H

#define GFC_FX_MAJOR_VERSION 2
#define GFC_FX_MINOR_VERSION 1
#define GFC_FX_BUILD_VERSION 57

#define GFC_FX_VERSION_STRING "2.1.57"

#if (defined(__APPLE__) && (defined(__GNUC__) || defined(__xlC__) || defined(__xlc__))) || defined(__MACOS__)
#define GFC_OS_DARWIN
#define GFC_OS_MAC
#elif defined(_XBOX)

#if (_XBOX_VER >= 200)
#define GFC_OS_XBOX360
#else
#define GFC_OS_XBOX
#endif
#elif defined(_WIN32_WCE)
#define GFC_OS_WINCE
#elif (defined(WIN64) || defined(_WIN64) || defined(__WIN64__))
#define GFC_OS_WIN32
#elif (defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__))
#define GFC_OS_WIN32
#elif defined(__MWERKS__) && defined(__INTEL__)
#define GFC_OS_WIN32
#elif defined(__linux__) || defined(__linux)
#define GFC_OS_LINUX
#elif (defined(_PSP) || defined(__psp__))
#define GFC_OS_PSP
#elif (defined(_EE) && defined(_MIPSEL)) || (defined(__mips__) && defined(__R5900__)) || defined(__MIPS_PSX2__)
#define GFC_OS_PS2
#elif defined(__PPU__)
#define GFC_OS_PS3
#elif defined(RVL)
#define GFC_OS_WII
#elif defined(GEKKO)
#define GFC_OS_GAMECUBE
#elif defined(__QNX__)
#define GFC_OS_QNX
#elif defined(__symbian__)
#define GFC_OS_SYMBIAN
#else
#define GFC_OS_OTHER
#endif

#if defined(__x86_64__) || defined(WIN64) || defined(_WIN64) || defined(__WIN64__)
#define GFC_CPU_X86_64
#define GFC_64BIT_POINTERS
#elif defined(__i386__) || defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX)
#define GFC_CPU_X86
#elif defined(__powerpc64__) || defined(GFC_OS_PS3) || defined(GFC_OS_XBOX360) || defined(GFC_OS_WII)
#define GFC_CPU_PPC64

#elif defined(__ppc__)
#define GFC_CPU_PPC
#else
#define GFC_CPU_OTHER
#endif

#include "GConfig.h"

#if defined(_WIN32_X11_)
#define GFC_WS_X11

#elif defined(GFC_OS_WIN32)
#define GFC_WS_WIN32

#if defined(GFC_BUILD_MFC)
#include <afx.h>
#elif !defined(_WINDOWS_)

#endif

#elif defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)
#include <xtl.h>

#elif defined(GFC_OS_UNIX) || defined(GFC_OS_LINUX)
#if defined(GFC_OS_DARWIN) && !defined(__USE_WS_X11__)
#define GFC_WS_MACX
#else
#define GFC_WS_X11
#endif
#else

#endif

#if defined(__INTEL_COMPILER)

#define GFC_CC_INTEL __INTEL_COMPILER

#elif defined(_MSC_VER)

#define GFC_CC_MSVC _MSC_VER

#elif defined(__MWERKS__)

#define GFC_CC_MWERKS __MWERKS__

#elif defined(__BORLANDC__) || defined(__TURBOC__)

#define GFC_CC_BORLAND __BORLANDC__

#elif defined(__SNC__)
#define GFC_CC_SNC

#elif defined(__GNUC__)
#define GFC_CC_GNU

#elif defined(__RENESAS__) && defined(_SH)
#define GFC_CC_RENESAS

#else
#error "GFC does not support this Compiler - contact support@scaleform.com"
#endif

#if defined(GFC_BUILD_STLPORT) || defined(_STLPORT)
#define GFC_GTL_STLPORT

#ifdef GFC_BUILD_STLSHARED

#define GTL _STL
#define GTLX _STLEXT
#define GFC_GTL_HEADER(file) <gtl/stlport/file>
#else
#define GTL _STL
#define GTLX GTL
#define GFC_GTL_HEADER(file) <gtl/stlport_local/gtl_##file>
#endif

#ifdef BUILD_GKERNEL
#define _STLP_DESIGNATED_DLL 1
#endif
#define _STLP_USE_DECLSPEC 1

#elif defined(GFC_BUILD_STLSGI)
#define GFC_GTL_STLSGI

#ifdef GFC_BUILD_STLSHARED
#define GTL std
#define GTLX stdext
#define GFC_GTL_HEADER(file) <gtl/stlsgi/file>
#define __STL_OWN_NAMESPACE
#else
#define GTL stlsgi
#define GTLX GTL
#define GFC_GTL_HEADER(file) <gtl/stlsgi_local/gtl_##file>
#endif

#elif defined(GFC_CC_SNC)
#define GFC_GTL_STLSTD
#define GTL _STL
#define GTLX GTL
#define GFC_GTL_HEADER(file) <file>
#else
#define GFC_GTL_STLSTD
#define GTL std
#define GTLX stdext
#define GFC_GTL_HEADER(file) <file>
#endif

#if defined(GFC_CC_SNC)
#pragma diag_suppress = 68
#pragma diag_suppress = 112

#pragma diag_suppress = 175

#pragma diag_suppress = 178
#pragma diag_suppress = 382
#pragma diag_suppress = 552
#pragma diag_suppress = 613
#pragma diag_suppress = 999
#endif

#ifdef GFC_OS_LINUX

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#endif

#ifdef GFC_OS_SYMBIAN
#include <_ansi.h>
#undef _STRICT_ANSI
#include <stdlib.h>
#endif

#include <stddef.h>
#include <limits.h>
#include <float.h>

#if (defined(GFC_OS_PSP) || defined(GFC_OS_PS2)) && !defined(GFC_NO_DOUBLE)
#define GFC_NO_DOUBLE
#endif

#ifndef GFC_FORCE_RELEASE_LIBS
#ifdef GFC_CC_MSVC
#ifdef _DEBUG
#ifndef GFC_BUILD_DEBUG
#define GFC_BUILD_DEBUG
#endif
#endif
#endif
#endif

#ifdef GFC_OS_XBOX
#ifndef GFC_BUILD_STATICLIB
#define GFC_BUILD_STATICLIB
#endif
#endif

#if defined(GFC_BUILD_STATICLIB)

#define GFC_STATICLIB_LINK(libname)                                                                                    \
    extern "C" void GFC_ForceLink_##libname();                                                                         \
    class GForceLink_##libname                                                                                         \
    {                                                                                                                  \
      public:                                                                                                          \
        GForceLink_##libname()                                                                                         \
        {                                                                                                              \
            GFC_ForceLink_##libname();                                                                                 \
        }                                                                                                              \
    };                                                                                                                 \
    static GForceLink_##libname GFC_ForceLinkLib_##libname;
#else
#define GFC_STATICLIB_LINK(libname)
#endif

#define GFC_LITTLE_ENDIAN 1
#define GFC_BIG_ENDIAN 2

typedef int SInt;
typedef unsigned int UInt;

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

#if defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360) || defined(GFC_OS_WINCE)

#ifdef GFC_BUILD_STATICLIB

#define GIMPORT
#define GEXPORT
#else
#define GIMPORT __declspec(dllimport)
#define GEXPORT __declspec(dllexport)
#endif

#define GEXPORTC extern "C" GEXPORT

#define GFC_BUILD

#define GFASTCALL __fastcall
#define GSTDCALL __stdcall
#define GCDECL __cdecl

#if defined(GFC_OS_XBOX360)
#define GFC_BYTE_ORDER GFC_BIG_ENDIAN
#else
#define GFC_BYTE_ORDER GFC_LITTLE_ENDIAN
#endif

#if defined(GFC_CC_MSVC)

#pragma warning(disable : 4127)

#pragma warning(disable : 4530)
#if (GFC_CC_MSVC < 1300)

#pragma warning(disable : 4514)

#pragma warning(disable : 4710)

#pragma warning(disable : 4714)

#pragma warning(disable : 4786)
#endif
#endif

#if defined(GFC_CC_MSVC)
#define GASM _asm
#else
#define GASM asm
#endif

#if defined(GFC_CC_MSVC)
#define GINLINE __forceinline
#else
#define GINLINE inline
#endif

typedef char Char;

typedef char SInt8;
typedef unsigned char UInt8;
typedef SInt8 SByte;
typedef UInt8 UByte;

typedef short SInt16;
typedef unsigned short UInt16;

typedef long SInt32;
typedef unsigned long UInt32;

typedef __int64 SInt64;
typedef unsigned __int64 UInt64;

typedef float Float;

#ifdef GFC_NO_DOUBLE
typedef float Double;
#else
typedef double Double;
#endif

#ifdef UNICODE
#define GSTR(str) L##str
#else
#define GSTR(str) str
#endif

#else

#define GIMPORT
#define GEXPORT
#define GEXPORTC extern "C" GEXPORT

#define GFC_BUILD

#define GASM __asm__
#define GASM_PROC(procname) GASM
#define GASM_END GASM

#define GINLINE inline

#define GFASTCALL
#define GSTDCALL
#define GCDECL

#if (defined(GFC_OS_PSP) || defined(GFC_OS_PS2))
#define GFC_BYTE_ORDER GFC_LITTLE_ENDIAN
#elif (defined(BYTE_ORDER) && (BYTE_ORDER == BIG_ENDIAN)) || (defined(_BYTE_ORDER) && (_BYTE_ORDER == _BIG_ENDIAN))
#define GFC_BYTE_ORDER GFC_BIG_ENDIAN
#elif (defined(GFC_OS_PS3) || defined(__ARMEB__) || defined(GFC_CPU_PPC) || defined(GFC_CPU_PPC64))
#define GFC_BYTE_ORDER GFC_BIG_ENDIAN
#elif defined(GFC_OS_WII)
#define GFC_BYTE_ORDER GFC_BIG_ENDIAN
#else
#define GFC_BYTE_ORDER GFC_LITTLE_ENDIAN
#endif

typedef char Char;

#if defined(GFC_OS_MAC)

typedef int SInt8 __attribute__((__mode__(__QI__)));
typedef unsigned int UInt8 __attribute__((__mode__(__QI__)));
typedef int SByte __attribute__((__mode__(__QI__)));
typedef unsigned int UByte __attribute__((__mode__(__QI__)));

typedef int SInt16 __attribute__((__mode__(__HI__)));
typedef unsigned int UInt16 __attribute__((__mode__(__HI__)));

typedef long SInt32;
typedef unsigned long UInt32;

typedef int SInt64 __attribute__((__mode__(__DI__)));
typedef unsigned int UInt64 __attribute__((__mode__(__DI__)));

#elif defined(GFC_CC_GNU) || defined(GFC_CC_SNC)

typedef int SInt8 __attribute__((__mode__(__QI__)));
typedef unsigned int UInt8 __attribute__((__mode__(__QI__)));
typedef int SByte __attribute__((__mode__(__QI__)));
typedef unsigned int UByte __attribute__((__mode__(__QI__)));

typedef int SInt16 __attribute__((__mode__(__HI__)));
typedef unsigned int UInt16 __attribute__((__mode__(__HI__)));

typedef int SInt32 __attribute__((__mode__(__SI__)));
typedef unsigned int UInt32 __attribute__((__mode__(__SI__)));

typedef int SInt64 __attribute__((__mode__(__DI__)));
typedef unsigned int UInt64 __attribute__((__mode__(__DI__)));

#elif defined(GFC_OS_WII)
#include <types.h>

typedef s8 SInt8;
typedef u8 UInt8;
typedef s8 SByte;
typedef u8 UByte;

typedef s16 SInt16;
typedef u16 UInt16;

typedef s32 SInt32;
typedef u32 UInt32;

typedef s64 SInt64;
typedef u64 UInt64;

#elif (defined(GFC_OS_PS2) || defined(GFC_OS_PSP)) && defined(GFC_CC_MWERKS)

typedef char SInt8;
typedef unsigned char UInt8;
typedef char SByte;
typedef unsigned char UByte;

typedef short SInt16;
typedef unsigned short UInt16;

typedef int SInt32;
typedef unsigned int UInt32;

typedef signed long long SInt64;
typedef unsigned long long UInt64;

#elif defined(GFC_CC_RENESAS)

typedef unsigned short wchar_t;

typedef char Char;

typedef char SInt8;
typedef unsigned char UInt8;
typedef SInt8 SByte;
typedef UInt8 UByte;

typedef short SInt16;
typedef unsigned short UInt16;

typedef long SInt32;
typedef unsigned long UInt32;

typedef long long SInt64;
typedef unsigned long long UInt64;

#else
#include <sys/types.h>

typedef int8_t SInt8;
typedef uint8_t UInt8;
typedef int8_t SByte;
typedef uint8_t UByte;

typedef int16_t SInt16;
typedef uint16_t UInt16;

typedef int32_t SInt32;
typedef uint32_t UInt32;

typedef int64_t SInt64;
typedef uint64_t UInt64;

#endif

typedef float Float;

#ifdef GFC_NO_DOUBLE
typedef float Double;
#else
typedef double Double;
#endif

#endif

typedef SInt SFix16;
typedef UInt UFix16;
typedef SInt SFix8;
typedef UInt UFix8;

#include "GDebug.h"

#define GCOMPILER_ASSERT(x)                                                                                            \
    switch (0)                                                                                                         \
    {                                                                                                                  \
    case 0:                                                                                                            \
    case x:;                                                                                                           \
    }

#if defined(GFC_CC_GNU)
#define GUNUSED(a) ({ __typeof__(&a) __attribute__((unused)) __tmp = &a; })
#define GUNUSED2(a, b)                                                                                                 \
    GUNUSED(a);                                                                                                        \
    GUNUSED(b)
#define GUNUSED3(a, b, c)                                                                                              \
    GUNUSED2(a, c);                                                                                                    \
    GUNUSED(b)
#define GUNUSED4(a, b, c, d)                                                                                           \
    GUNUSED3(a, c, d);                                                                                                 \
    GUNUSED(b)
#else
#define GUNUSED(a) (a)
#define GUNUSED2(a, b)                                                                                                 \
    (a);                                                                                                               \
    (b)
#define GUNUSED3(a, b, c)                                                                                              \
    (a);                                                                                                               \
    (b);                                                                                                               \
    (c)
#define GUNUSED4(a, b, c, d)                                                                                           \
    (a);                                                                                                               \
    (b);                                                                                                               \
    (c);                                                                                                               \
    (d)
#endif

#if defined(GFC_CC_MSVC)
#define GUINT64(x) x
#else
#define GUINT64(x) x##LL
#endif

#define GFC_MAX_SINT8 SInt8(0x7F)
#define GFC_MIN_SINT8 SInt8(0x80)
#define GFC_MAX_UINT8 UInt8(0xFF)
#define GFC_MIN_UINT8 UInt8(0x00)

#define GFC_MAX_SBYTE GFC_MAX_SINT8
#define GFC_MIN_SBYTE GFC_MIN_SINT8
#define GFC_MAX_UBYTE GFC_MAX_UINT8
#define GFC_MIN_UBYTE GFC_MIN_UINT8

#define GFC_MAX_SINT16 SInt16(SHRT_MAX)
#define GFC_MIN_SINT16 SInt16(SHRT_MIN)
#define GFC_MAX_UINT16 UInt16(USHRT_MAX)
#define GFC_MIN_UINT16 UInt16(0)

#define GFC_MAX_SINT32 SInt32(INT_MAX)
#define GFC_MIN_SINT32 SInt32(INT_MIN)
#define GFC_MAX_UINT32 UInt32(UINT_MAX)
#define GFC_MIN_UINT32 UInt32(0)

#define GFC_MAX_SINT64 SInt64(0x7FFFFFFFFFFFFFFF)
#define GFC_MIN_SINT64 SInt64(0x8000000000000000)
#define GFC_MAX_UINT64 UInt64(0xFFFFFFFFFFFFFFFF)
#define GFC_MIN_UINT64 UInt64(0)

#define GFC_MAX_SINT SInt(GFC_MAX_SINT32)
#define GFC_MIN_SINT SInt(GFC_MIN_SINT32)
#define GFC_MAX_UINT UInt(GFC_MAX_UINT32)
#define GFC_MIN_UINT UInt(GFC_MIN_UINT32)

#if defined(GFC_64BIT_POINTERS)
#define GFC_MAX_SPINT GFC_MAX_SINT64
#define GFC_MIN_SPINT GFC_MIN_SINT64
#define GFC_MAX_UPINT GFC_MAX_UINT64
#define GFC_MIN_UPINT GFC_MIN_UINT64
#else
#define GFC_MAX_SPINT GFC_MAX_SINT
#define GFC_MIN_SPINT GFC_MIN_SINT
#define GFC_MAX_UPINT GFC_MAX_UINT
#define GFC_MIN_UPINT GFC_MIN_UINT
#endif

#define GFC_MIN_FLOAT Float(FLT_MIN)
#define GFC_MAX_FLOAT Float(FLT_MAX)

#ifdef GFC_NO_DOUBLE

#define GFC_MIN_DOUBLE Double(FLT_MIN)
#define GFC_MAX_DOUBLE Double(FLT_MAX)
#else

#define GFC_MIN_DOUBLE Double(DBL_MIN)
#define GFC_MAX_DOUBLE Double(DBL_MAX)
#endif

#define GFC_FLAG32(value) (UInt32(value))
#define GFC_FLAG64(value) (UInt64(value))

#if defined(_XBOX)

#define SYSTEMALIGNMENT 16
#else

#define SYSTEMALIGNMENT 4
#endif

namespace GTL
{

template <typename T> GINLINE const T gmin(const T a, const T b)
{
    return (a < b) ? a : b;
}
template <typename T> GINLINE const T gmax(const T a, const T b)
{
    return (b < a) ? a : b;
}
template <typename T> GINLINE const T gclamp(const T v, const T minVal, const T maxVal)
{
    return gmax<T>(minVal, gmin<T>(v, maxVal));
}

template <typename T> GINLINE void gswap(T &a, T &b)
{
    T temp(a);
    a = b;
    b = temp;
}

template <typename T> GINLINE const T gpmin(const T a, const T b)
{
    GCOMPILER_ASSERT(sizeof(T) == sizeof(UPInt));
    return (a < b) ? a : b;
}
template <typename T> GINLINE const T gpmax(const T a, const T b)
{
    GCOMPILER_ASSERT(sizeof(T) == sizeof(UPInt));
    return (b < a) ? a : b;
}

template <typename T> GINLINE const T gabs(const T v)
{
    return (v >= 0) ? v : -v;
}

#if defined(_XBOX)

inline float gabs(float a)
{
    return (float)__fabs(a);
}
inline double gabs(double a)
{
    return __fabs(a);
}

inline float gmax(float a, float b)
{
    return (float)__fsel(a - b, a, b);
}
inline double gmax(double a, double b)
{
    return __fsel(a - b, a, b);
}

inline float gmin(float a, float b)
{
    return (float)__fsel(b - a, a, b);
}
inline double gmin(double a, double b)
{
    return __fsel(b - a, a, b);
}

#endif

}; // namespace GTL

#ifdef GFC_BUILD_DEBUG
#define GFC_BUILD_STRING "Debug"
#else
#define GFC_BUILD_STRING "Release"
#endif

#ifdef GFC_DOM_INCLUDE

#define GFC_BUILD_MFC

#define GFC_BUILD_STLPORT
#define GFC_BUILD_STLSGI
#define GFC_BUILD_STLSTD

#define GFC_BUILD_DEBUG

#define GFC_BUILD_STATICLIB

#define GFC_BUILD_NEW_OVERRIDE

#define GFC_BUILD_DEFINE_NEW

#define GFC_BUILD_PURIFY

#define GFC_BUILD_EVAL

#endif

#endif
