// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxASString.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxDate.h"

#ifndef GFC_NO_FXPLAYER_AS_DATE

#if defined(GFC_OS_WIN32) || defined(GFC_OS_XBOX) || defined(GFC_OS_XBOX360)
#include <sys/timeb.h>
# if defined(GFC_OS_WIN32)
#include <windows.h>
# endif
#elif defined(GFC_OS_WINCE)
#include <windows.h>
#elif defined(GFC_OS_PS3)
#include <cell/rtc.h>
#elif defined(GFC_OS_PS2)
#include <sifdev.h>
#elif defined(GFC_OS_PSP)
#include <rtcsvc.h>
#elif defined(GFC_OS_WII)
#include <revolution/os.h>
#elif defined(GFC_CC_RENESAS) && defined(DMP_SDK)
#include <dk_time.h>
#else
#include <sys/time.h>
#endif
// FUNCTION: 0x009C0C00
static inline bool IsLeapYear(SInt yArg)
{
    return 0 == (yArg % 4) && ((yArg % 100) || 0 == (yArg % 400));
}

// FUNCTION: 0x009C0C50
static inline SInt StartOfYear (SInt yArg)
{
    yArg -= 1970;
    return 365 * yArg + ((yArg+1) / 4) - ((yArg+69) / 100) + ((yArg+369) / 400);
}

// FUNCTION: 0x009C0CA0
void GASDate::UpdateLocal()
{
    LTime = Time + LocalOffset;
    LDate = Date + LocalOffset;
    LJDate = JDate;
    LYear = Year;
    if (LTime >= 86400000 || LTime < 0)
    {
        SInt ddVar = ((LTime + 864000000) / 86400000) - 10;
        LJDate += ddVar;
        LTime -= ddVar * 86400000;
        if (LJDate >= (IsLeapYear(LYear) ? 366 : 365))
        {
            LJDate -= IsLeapYear(LYear) ? 366 : 365;
            LYear++;
        }
        else if (LJDate < 0)
        {
            LYear--;
            LJDate += IsLeapYear(LYear) ? 366 : 365;
        }
    }
}

// FUNCTION: 0x009C0D50
void GASDate::UpdateGMT()
{
    Time = LTime - LocalOffset;
    Date = LDate - LocalOffset;
    JDate = LJDate;
    Year = LYear;
    if (Time >= 86400000 || Time < 0)
    {
        SInt ddVar = ((Time + 864000000) / 86400000) - 10;
        JDate += ddVar;
        Time -= ddVar * 86400000;
        if (JDate >= (IsLeapYear(Year) ? 366 : 365))
        {
            JDate -= IsLeapYear(Year) ? 366 : 365;
            Year++;
        }
        else if (JDate < 0)
        {
            Year--;
            JDate += IsLeapYear(Year);
        }
    }
}

// FUNCTION: 0x009C0E00
void GASDate::SetDate(SInt64 valArg)
{
    SInt64 daysVar = valArg / 86400000;
    Time = SInt32(valArg % 86400000);
    SInt64 qcentsVar = daysVar / (400 * 365 + 97);
    SInt64 qcdaysVar = daysVar % (400 * 365 + 97);
    Year = 1970 + SInt32(qcentsVar * 400);
    while (qcdaysVar >= (IsLeapYear(Year) ? 366 : 365))
    {
        qcdaysVar -= IsLeapYear(Year) ? 366 : 365;
        Year++;
    }
    JDate = SInt(qcdaysVar);
    Date = valArg;
    UpdateLocal();
}

static const int months[2][12] = {{31,59,90,120,151,181,212,243,273,304,334,365},
    {31,60,91,121,152,182,213,244,274,305,335,366}};

static const char *daynames[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
static const char *monthnames[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

static const GASNameFunction GAS_DateFunctionTable[] =
{
    { "getDate", &GASDateProto::DateGetDate },
    { "getDay", &GASDateProto::DateGetDay },
    { "getFullYear", &GASDateProto::DateGetFullYear },
    { "getHours", &GASDateProto::DateGetHours },
    { "getMilliseconds", &GASDateProto::DateGetMilliseconds },
    { "getMinutes", &GASDateProto::DateGetMinutes },
    { "getMonth", &GASDateProto::DateGetMonth },
    { "getSeconds", &GASDateProto::DateGetSeconds },
    { "getTime", &GASDateProto::DateGetTime },
    { "getTimezoneOffset", &GASDateProto::DateGetTimezoneOffset },
    { "getYear", &GASDateProto::DateGetYear },
    { "getUTCDate", &GASDateProto::DateGetUTCDate },
    { "getUTCDay", &GASDateProto::DateGetUTCDay },
    { "getUTCFullYear", &GASDateProto::DateGetUTCFullYear },
    { "getUTCHours", &GASDateProto::DateGetUTCHours },
    { "getUTCMilliseconds", &GASDateProto::DateGetUTCMilliseconds },
    { "getUTCMinutes", &GASDateProto::DateGetUTCMinutes },
    { "getUTCMonth", &GASDateProto::DateGetUTCMonth },
    { "getUTCSeconds", &GASDateProto::DateGetUTCSeconds },
    { "getUTCYear", &GASDateProto::DateGetUTCYear },

    { "setDate", &GASDateProto::DateSetDate },
    { "setFullYear", &GASDateProto::DateSetFullYear },
    { "setHours", &GASDateProto::DateSetHours },
    { "setMilliseconds", &GASDateProto::DateSetMilliseconds },
    { "setMinutes", &GASDateProto::DateSetMinutes },
    { "setMonth", &GASDateProto::DateSetMonth },
    { "setSeconds", &GASDateProto::DateSetSeconds },
    { "setTime", &GASDateProto::DateSetTime },
    { "setYear", &GASDateProto::DateSetYear },
    { "setUTCDate", &GASDateProto::DateSetUTCDate },
    { "setUTCFullYear", &GASDateProto::DateSetUTCFullYear },
    { "setUTCHours", &GASDateProto::DateSetUTCHours },
    { "setUTCMilliseconds", &GASDateProto::DateSetUTCMilliseconds },
    { "setUTCMinutes", &GASDateProto::DateSetUTCMinutes },
    { "setUTCSeconds", &GASDateProto::DateSetUTCSeconds },
    { "setUTCMonth", &GASDateProto::DateSetUTCMonth },
    { "setUTCYear", &GASDateProto::DateSetUTCYear },

    { "toString", &GASDateProto::DateToString },
    { "valueOf", &GASDateProto::DateValueOf },
    { 0, 0 }
};

const GASNameFunction GASDateCtorFunction::StaticFunctionTable[] =
{
    { "UTC", &GASDateCtorFunction::DateUTC },
    { 0, 0 }
};

// FUNCTION: 0x009C2A70
void GASDateCtorFunction::DateUTC (const GASFnCall& fnArg)
{
    if (fnArg.NArgs >= 2)
    {
        SInt iVar = (SInt)fnArg.Arg(0).ToNumber(fnArg.Env);
        SInt yVar = iVar > 99 || iVar < 0 ? iVar : 1900 + iVar;
        GASNumber daysVar = GASNumber(StartOfYear(yVar));
        GASNumber msVar = 0;
        iVar = (SInt)fnArg.Arg(1).ToNumber(fnArg.Env);
        if (iVar)
        daysVar += months[IsLeapYear(yVar)][iVar-1];
        if (fnArg.NArgs >= 3)
        daysVar += (SInt)fnArg.Arg(2).ToNumber(fnArg.Env)-1;

        if (fnArg.NArgs >= 4)
        msVar += fnArg.Arg(3).ToNumber(fnArg.Env) * 3600000;
        if (fnArg.NArgs >= 5)
        msVar += fnArg.Arg(4).ToNumber(fnArg.Env) * 60000;
        if (fnArg.NArgs >= 6)
        msVar += fnArg.Arg(5).ToNumber(fnArg.Env) * 1000;
        if (fnArg.NArgs >= 7)
        msVar += fnArg.Arg(6).ToNumber(fnArg.Env);

        fnArg.Result->SetNumber(msVar + daysVar * 86400000);
    }
    else
    fnArg.Result->SetNumber(0);
}

#else
#endif
