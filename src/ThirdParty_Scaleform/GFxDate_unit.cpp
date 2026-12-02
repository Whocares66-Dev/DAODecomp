// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxASString.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxDate.h"
#include <windows.h>
#include <sys/timeb.h>

#ifndef GFC_NO_FXPLAYER_AS_DATE

// FUNCTION: 0x009C0C00
inline bool __fastcall IsLeapYear(SInt yArg)
{
    return yArg % 4 == 0 && (yArg % 100 != 0 || yArg % 400 == 0);
}

// FUNCTION: 0x009C0C50
inline SInt __fastcall StartOfYear(SInt yArg)
{
    yArg = yArg - 1970;
    SInt leapDays = (yArg + 1) / 4 - (yArg + 69) / 100 + (yArg + 369) / 400;
    return yArg * 365 + leapDays;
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
        SInt shiftDays = (LTime + 864000000) / 86400000 - 10;
        LJDate += shiftDays;
        LTime -= shiftDays * 86400000;
        SInt yearLen = 365 + (IsLeapYear(LYear) ? 1 : 0);
        if (LJDate >= yearLen)
        {
            LJDate -= yearLen;
            ++LYear;
        }
        else if (LJDate < 0)
        {
            --LYear;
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
        SInt shiftDays = (Time + 864000000) / 86400000 - 10;
        JDate += shiftDays;
        Time -= shiftDays * 86400000;
        SInt yearLen = 365 + (IsLeapYear(Year) ? 1 : 0);
        if (JDate >= yearLen)
        {
            JDate -= yearLen;
            ++Year;
        }
        else if (JDate < 0)
        {
            --Year;
            JDate += IsLeapYear(Year);
        }
    }
}

// FUNCTION: 0x009C0E00
void GASDate::SetDate(SInt64 valArg)
{
    SInt64 wholeDays = valArg / 86400000;
    Time = SInt32(valArg % 86400000);
    SInt64 inCycle = wholeDays % 146097;
    Year = 1970 + SInt32(wholeDays / 146097) * 400;
    while (inCycle >= (IsLeapYear(Year) ? 366 : 365))
    {
        inCycle -= IsLeapYear(Year) ? 366 : 365;
        Year++;
    }
    JDate = SInt(inCycle);
    Date = valArg;
    UpdateLocal();
}

static const int months[2][12] = {{31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365},
                                  {31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366}};

// FUNCTION: 0x009C2A70
void GASDateCtorFunction::DateUTC(const GASFnCall &fnArg)
{
    if (fnArg.NArgs >= 2)
    {
        SInt argNum = (SInt)fnArg.Arg(0).ToNumber(fnArg.Env);
        SInt yearNum = (argNum <= 99 && argNum >= 0) ? argNum + 1900 : argNum;
        GASNumber dayCount = GASNumber(StartOfYear(yearNum));
        GASNumber msCount = 0;
        argNum = (SInt)fnArg.Arg(1).ToNumber(fnArg.Env);
        if (argNum != 0)
            dayCount = months[IsLeapYear(yearNum)][argNum - 1] + dayCount;
        if (fnArg.NArgs >= 3)
            dayCount = dayCount + ((SInt)fnArg.Arg(2).ToNumber(fnArg.Env) - 1);
        if (fnArg.NArgs >= 4)
            msCount = fnArg.Arg(3).ToNumber(fnArg.Env) * 3600000 + msCount;
        if (fnArg.NArgs >= 5)
            msCount = fnArg.Arg(4).ToNumber(fnArg.Env) * 60000 + msCount;
        if (fnArg.NArgs >= 6)
            msCount = fnArg.Arg(5).ToNumber(fnArg.Env) * 1000 + msCount;
        if (fnArg.NArgs >= 7)
            msCount = fnArg.Arg(6).ToNumber(fnArg.Env) + msCount;
        fnArg.Result->SetNumber(dayCount * 86400000 + msCount);
        return;
    }
    fnArg.Result->SetNumber(0);
}

// FUNCTION: 0x009C2D20 GASDateCtorFunction::GlobalCtor
void GASDateCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    GPtr<GASDate> DateObj;
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObject::Object_Date)
        DateObj = static_cast<GASDate *>(fn.ThisPtr);
    else
        DateObj = *new GASDate(fn.Env);

    if (fn.NArgs == 1)
        DateObj->SetDate((SInt64)fn.Arg(0).ToNumber(fn.Env));
    else if (fn.NArgs >= 2)
    {
        SInt i = (SInt)fn.Arg(0).ToNumber(fn.Env);
        SInt y = i > 99 || i < 0 ? i : 1900 + i;
        SInt32 days = StartOfYear(y), ms = 0;
        i = (SInt)fn.Arg(1).ToNumber(fn.Env);
        if (i)
            days += months[IsLeapYear(y)][i - 1];
        if (fn.NArgs >= 3)
            days += (SInt)fn.Arg(2).ToNumber(fn.Env) - 1;

        if (fn.NArgs >= 4)
            ms += (SInt)fn.Arg(3).ToNumber(fn.Env) * 3600000;
        if (fn.NArgs >= 5)
            ms += (SInt)fn.Arg(4).ToNumber(fn.Env) * 60000;
        if (fn.NArgs >= 6)
            ms += (SInt)fn.Arg(5).ToNumber(fn.Env) * 1000;
        if (fn.NArgs >= 7)
            ms += (SInt)fn.Arg(6).ToNumber(fn.Env);

        DateObj->LJDate = days - StartOfYear(y);
        DateObj->LYear = y;
        DateObj->LTime = ms;
        DateObj->LDate = SInt64(days) * SInt64(86400000) + ms;
        DateObj->UpdateGMT();
        DateObj->SetDate(DateObj->Date);
    }
    else
    {
        struct __timeb64 t;
        _ftime64_s(&t);
        TIME_ZONE_INFORMATION tz;
        DWORD r = GetTimeZoneInformation(&tz);
        long bias = tz.Bias;
        if (r == TIME_ZONE_ID_STANDARD)
        {
            bias += tz.StandardBias;
        }
        else if (r == TIME_ZONE_ID_DAYLIGHT)
        {
            bias += tz.DaylightBias;
        }
        DateObj->LocalOffset = -60000 * bias;
        DateObj->SetDate(SInt64(t.time) * 1000 + t.millitm);
    }
    fn.Result->SetAsObject(DateObj.GetPtr());
    fn.Result->SetString(fn.Result->ToString(fn.Env));
}
#else
#endif
