// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxDate.h"
#include <sys/timeb.h>

extern const char g_gasDateClassName[];

#ifndef GFC_NO_FXPLAYER_AS_DATE
static const SInt MsPerSecond = 1000;
static const SInt MsPerMinute = 60 * MsPerSecond;
static const SInt MsPerHour = 60 * MsPerMinute;
static const SInt MsPerDay = 24 * MsPerHour;
static const SInt DaysPer400Years = 400 * 365 + 97;

// Cumulative day counts for ordinary and leap years.
static const int g_gasDateDaysPerMonth[2][12] = {31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365,
                                                 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366};

const char *g_gasDateDayNames[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

const char *g_gasDateMonthNames[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                       "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

extern const GASNameFunction g_gasDateFunctionTable[];

// FUNCTION: 0x009C0BF0
const char *GASDate::GetTextValue(GASEnvironment *) const
{
    return "Date";
}

// FUNCTION: 0x009C0C00
inline bool __fastcall GASDate::IsLeapYear(SInt year)
{
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

// FUNCTION: 0x009C0C50
SInt __fastcall GASDate::DaysFromYear(SInt year)
{
    year -= 1970;
    SInt leapDays = (year + 1) / 4 - (year + 69) / 100 + (year + 369) / 400;
    return year * 365 + leapDays;
}

// FUNCTION: 0x009C0CA0
void GASDate::UpdateLocal()
{
    LTime = Time + LocalOffset;
    LDate = Date + LocalOffset;
    LJDate = JDate;
    LYear = Year;
    if (LTime >= MsPerDay || LTime < 0)
    {
        SInt shiftDays = (LTime + 10 * MsPerDay) / MsPerDay - 10;
        LJDate += shiftDays;
        LTime -= shiftDays * MsPerDay;
        SInt daysInYear = IsLeapYear(LYear) ? 366 : 365;
        if (LJDate >= daysInYear)
        {
            LJDate -= daysInYear;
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
    if (Time >= MsPerDay || Time < 0)
    {
        SInt shiftDays = (Time + 10 * MsPerDay) / MsPerDay - 10;
        JDate += shiftDays;
        Time -= shiftDays * MsPerDay;
        SInt daysInYear = IsLeapYear(Year) ? 366 : 365;
        if (JDate >= daysInYear)
        {
            JDate -= daysInYear;
            ++Year;
        }
        else if (JDate < 0)
        {
            --Year;
            // 0x009C0DE6 adds only the previous year's leap flag on this path.
            JDate += IsLeapYear(Year);
        }
    }
}

// FUNCTION: 0x009C0E00
void GASDate::SetDate(SInt64 utcMs)
{
    SInt64 wholeDays = utcMs / MsPerDay;
    Time = SInt32(utcMs % MsPerDay);
    SInt64 dayInCycle = wholeDays % DaysPer400Years;
    Year = 1970 + SInt32(wholeDays / DaysPer400Years) * 400;
    while (dayInCycle >= (IsLeapYear(Year) ? 366 : 365))
    {
        dayInCycle -= IsLeapYear(Year) ? 366 : 365;
        Year++;
    }
    JDate = SInt(dayInCycle);
    Date = utcMs;
    UpdateLocal();
}

// FUNCTION: 0x009C0F50
void GASDateProto::getTimezoneOffset(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber(self->LocalOffset / -MsPerMinute);
}

// FUNCTION: 0x009C0FD0
void GASDateProto::getMonth(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int year = self->LYear;
    int month = 0;
    int yearMod4 = year % 4;
    int dayOfYear = self->LJDate;
    for (; month < 12; ++month)
    {
        int isLeap = yearMod4 == 0 && (year % 100 != 0 || year % 400 == 0);
        if (dayOfYear < g_gasDateDaysPerMonth[static_cast<UByte>(isLeap)][month])
        {
            fn.Result->SetNumber(month);
            return;
        }
    }
    fn.Result->SetNumber(-1.0);
}

// FUNCTION: 0x009C10D0
void GASDateProto::getDate(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int year = self->LYear;
    UByte leap = GASDate::IsLeapYear(year);
    int dayOfYear = self->LJDate;
    if (dayOfYear < g_gasDateDaysPerMonth[leap][0])
    {
        GASNumber dayOfMonth = dayOfYear + 1;
        fn.Result->SetNumber(dayOfMonth);
        return;
    }
    int month = 1;
    int yearMod4 = year % 4;
    for (; month < 12; ++month)
    {
        int isLeap = yearMod4 == 0 && (year % 100 != 0 || year % 400 == 0);
        if (dayOfYear < g_gasDateDaysPerMonth[static_cast<UByte>(isLeap)][month])
        {
            fn.Result->SetNumber(dayOfYear - g_gasDateDaysPerMonth[leap][month - 1] + 1);
            return;
        }
    }
    fn.Result->SetNumber(-1.0);
}

// FUNCTION: 0x009C1220
void GASDateProto::getDay(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    // January 1, 1970 was Thursday (day 4 counting from Sunday).
    int days = static_cast<int>(self->LDate / MsPerDay);
    GASNumber weekday = (days + 4) % 7;
    fn.Result->SetNumber(weekday);
}

// FUNCTION: 0x009C12B0
void GASDateProto::DateGetTime(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber(static_cast<GASNumber>(self->Date));
}

// FUNCTION: 0x009C1310
void GASDateProto::getHours(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber(self->LTime / MsPerHour);
}

// FUNCTION: 0x009C1390
void GASDateProto::getMinutes(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber((self->LTime % MsPerHour) / MsPerMinute);
}

// FUNCTION: 0x009C1410
void GASDateProto::getSeconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber((self->LTime % MsPerMinute) / MsPerSecond);
}

// FUNCTION: 0x009C1490
void GASDateProto::getMilliseconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber(self->LTime % MsPerSecond);
}

// FUNCTION: 0x009C1500
void GASDateProto::getYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber(self->LYear - 1900);
}

// FUNCTION: 0x009C1570
void GASDateProto::getFullYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber(self->LYear);
}

// FUNCTION: 0x009C15D0
void GASDateProto::DateSetYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int year = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        if (year >= 0 && year <= 99)
            year += 1900;
        if (self->LJDate >= 60)
        {
            self->LJDate -= GASDate::IsLeapYear(self->LYear);
            self->LJDate += GASDate::IsLeapYear(year);
        }
        SInt64 days = GASDate::DaysFromYear(year) + self->LJDate;
        self->LDate = days * MsPerDay + self->LTime;
        self->LYear = year;
        self->UpdateGMT();
    }
}

// FUNCTION: 0x009C16A0
void GASDateProto::setFullYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int year = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        if (self->LJDate >= 60)
        {
            self->LJDate -= GASDate::IsLeapYear(self->LYear);
            self->LJDate += GASDate::IsLeapYear(year);
        }
        SInt64 days = GASDate::DaysFromYear(year) + self->LJDate;
        self->LDate = days * MsPerDay + self->LTime;
        self->LYear = year;
        self->UpdateGMT();
    }
}

// FUNCTION: 0x009C1760
void GASDateProto::setMonth(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int month = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        getDate(fn);
        int day = static_cast<int>(fn.Result->ToNumber(fn.Env));
        int previousDay = self->LJDate;
        int start = 0;
        if (month > 0)
            start = g_gasDateDaysPerMonth[GASDate::IsLeapYear(self->LYear)][month - 1];
        int length = g_gasDateDaysPerMonth[GASDate::IsLeapYear(self->LYear)][month] - start;
        if (day > length)
            day = length;
        self->LJDate = day + start - 1;
        self->LDate += (self->LJDate - previousDay) * SInt64(MsPerDay);
        fn.Result->SetUndefined();
    }
}

// FUNCTION: 0x009C1870
void GASDateProto::setDate(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int dayOfMonth = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int year = self->LYear;
        int month = 0;
        int yearMod4 = year % 4;
        int dayOfYear = self->LJDate;
        for (; month < 12; ++month)
        {
            int isLeap = yearMod4 == 0 && (year % 100 != 0 || year % 400 == 0);
            if (dayOfYear < g_gasDateDaysPerMonth[static_cast<UByte>(isLeap)][month])
            {
                int start = month != 0 ? g_gasDateDaysPerMonth[GASDate::IsLeapYear(year)][month - 1] : 0;
                int dayDelta = start - dayOfYear + dayOfMonth - 1;
                self->LJDate += dayDelta;
                self->LDate += dayDelta * SInt64(MsPerDay);
                self->UpdateGMT();
                return;
            }
        }
    }
}

// FUNCTION: 0x009C19A0
void GASDateProto::DateSetTime(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, g_gasDateClassName);
    GASDate *date = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
        date->SetDate(SInt64(fn.Arg(0).ToNumber(fn.Env)));
}

// FUNCTION: 0x009C1A00
void GASDateProto::setHours(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int value = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int delta = (value - self->LTime / MsPerHour) * MsPerHour;
        self->LDate += delta;
        self->LTime += delta;
        self->UpdateGMT();
    }
}

// FUNCTION: 0x009C1A90
void GASDateProto::setMinutes(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int value = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int delta = (value - (self->LTime % MsPerHour) / MsPerMinute) * MsPerMinute;
        self->LDate += delta;
        self->LTime += delta;
        self->UpdateGMT();
    }
}

// FUNCTION: 0x009C1B30
void GASDateProto::setSeconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int value = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int delta = (value - (self->LTime % MsPerMinute) / MsPerSecond) * MsPerSecond;
        self->LDate += delta;
        self->LTime += delta;
        self->UpdateGMT();
    }
}

// FUNCTION: 0x009C1BD0
void GASDateProto::setMilliseconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int value = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int delta = value - self->LTime % MsPerSecond;
        self->LDate += delta;
        self->LTime += delta;
        self->UpdateGMT();
    }
}

// FUNCTION: 0x009C1C50
void GASDateProto::getUTCMonth(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int year = self->Year;
    int month = 0;
    int yearMod4 = year % 4;
    int dayOfYear = self->JDate;
    for (; month < 12; ++month)
    {
        int isLeap = yearMod4 == 0 && (year % 100 != 0 || year % 400 == 0);
        if (dayOfYear < g_gasDateDaysPerMonth[static_cast<UByte>(isLeap)][month])
        {
            fn.Result->SetNumber(month);
            return;
        }
    }
    fn.Result->SetNumber(-1.0);
}

// FUNCTION: 0x009C1D50
void GASDateProto::getUTCDate(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int year = self->Year;
    UByte leap = GASDate::IsLeapYear(year);
    int dayOfYear = self->JDate;
    if (dayOfYear < g_gasDateDaysPerMonth[leap][0])
    {
        GASNumber dayOfMonth = dayOfYear + 1;
        fn.Result->SetNumber(dayOfMonth);
        return;
    }
    int month = 1;
    int yearMod4 = year % 4;
    for (; month < 12; ++month)
    {
        int isLeap = yearMod4 == 0 && (year % 100 != 0 || year % 400 == 0);
        if (dayOfYear < g_gasDateDaysPerMonth[static_cast<UByte>(isLeap)][month])
        {
            fn.Result->SetNumber(dayOfYear - g_gasDateDaysPerMonth[leap][month - 1] + 1);
            return;
        }
    }
    fn.Result->SetNumber(-1.0);
}

// FUNCTION: 0x009C1EA0
void GASDateProto::getUTCDay(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber((static_cast<int>(self->Date / MsPerDay) + 4) % 7);
}

// FUNCTION: 0x009C1F30
void GASDateProto::getUTCHours(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber(self->Time / MsPerHour);
}

// FUNCTION: 0x009C1FB0
void GASDateProto::getUTCMinutes(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber((self->Time % MsPerHour) / MsPerMinute);
}

// FUNCTION: 0x009C2030
void GASDateProto::getUTCSeconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber((self->Time % MsPerMinute) / MsPerSecond);
}

// FUNCTION: 0x009C20B0
void GASDateProto::getUTCMilliseconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber(self->Time % MsPerSecond);
}

// FUNCTION: 0x009C2120
void GASDateProto::getUTCYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber(self->Year - 1900);
}

// FUNCTION: 0x009C2190
void GASDateProto::getUTCFullYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    fn.Result->SetNumber(self->Year);
}

// FUNCTION: 0x009C21F0
void GASDateProto::setUTCYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int year = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        if (year >= 0 && year <= 99)
            year += 1900;
        if (self->JDate >= 60)
        {
            self->JDate -= GASDate::IsLeapYear(self->Year);
            self->JDate += GASDate::IsLeapYear(year);
        }
        SInt64 days = GASDate::DaysFromYear(year) + self->JDate;
        self->Date = days * MsPerDay + self->Time;
        self->Year = year;
        self->UpdateLocal();
    }
}

// FUNCTION: 0x009C22C0
void GASDateProto::setUTCFullYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int year = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        if (self->JDate >= 60)
        {
            self->JDate -= GASDate::IsLeapYear(self->Year);
            self->JDate += GASDate::IsLeapYear(year);
        }
        SInt64 days = GASDate::DaysFromYear(year) + self->JDate;
        self->Date = days * MsPerDay + self->Time;
        self->Year = year;
        self->UpdateLocal();
    }
}

// FUNCTION: 0x009C2380
void GASDateProto::setUTCMonth(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int newMonth = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int year = self->Year;
        int currentMonth = 0;
        int yearMod4 = year % 4;
        int dayOfYear = self->JDate;
        for (; currentMonth < 12; ++currentMonth)
        {
            int isLeap = yearMod4 == 0 && (year % 100 != 0 || year % 400 == 0);
            if (dayOfYear < g_gasDateDaysPerMonth[static_cast<UByte>(isLeap)][currentMonth])
            {
                UByte leap = GASDate::IsLeapYear(year);
                int dayDelta = g_gasDateDaysPerMonth[leap][newMonth] - g_gasDateDaysPerMonth[leap][currentMonth];
                self->JDate += dayDelta;
                self->Date += dayDelta * SInt64(MsPerDay);
                self->UpdateLocal();
                return;
            }
        }
    }
}

// FUNCTION: 0x009C24B0
void GASDateProto::setUTCDate(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int dayOfMonth = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int year = self->Year;
        int month = 0;
        int yearMod4 = year % 4;
        int dayOfYear = self->JDate;
        for (; month < 12; ++month)
        {
            int isLeap = yearMod4 == 0 && (year % 100 != 0 || year % 400 == 0);
            if (dayOfYear < g_gasDateDaysPerMonth[static_cast<UByte>(isLeap)][month])
            {
                int start = month ? g_gasDateDaysPerMonth[GASDate::IsLeapYear(year)][month - 1] : 0;
                int dayDelta = start - dayOfYear + dayOfMonth - 1;
                self->JDate += dayDelta;
                self->Date += dayDelta * SInt64(MsPerDay);
                self->UpdateLocal();
                return;
            }
        }
    }
}

// FUNCTION: 0x009C25E0
void GASDateProto::setUTCHours(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int value = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int delta = (value - self->Time / MsPerHour) * MsPerHour;
        self->Date += delta;
        self->Time += delta;
        self->UpdateLocal();
    }
}

// FUNCTION: 0x009C2670
void GASDateProto::setUTCMinutes(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int value = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int delta = (value - (self->Time % MsPerHour) / MsPerMinute) * MsPerMinute;
        self->Date += delta;
        self->Time += delta;
        self->UpdateLocal();
    }
}

// FUNCTION: 0x009C2710
void GASDateProto::setUTCSeconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int value = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int delta = (value - (self->Time % MsPerMinute) / MsPerSecond) * MsPerSecond;
        self->Date += delta;
        self->Time += delta;
        self->UpdateLocal();
    }
}

// FUNCTION: 0x009C27B0
void GASDateProto::setUTCMilliseconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int value = static_cast<int>(fn.Arg(0).ToNumber(fn.Env));
        int delta = value - self->Time % MsPerSecond;
        self->Date += delta;
        self->Time += delta;
        self->UpdateLocal();
    }
}

// FUNCTION: 0x009C2830
void GASDateProto::toString(const GASFnCall &fn)
{
    char buffer[128];
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int year = self->LYear;
    int month = 0;
    int foundMonth = 0;
    int dayOfMonth = 0;
    int yearMod4 = year % 4;
    for (; month < 12; ++month)
    {
        int dayOfYear = self->LJDate;
        int isLeap = yearMod4 == 0 && (year % 100 != 0 || year % 400 == 0);
        if (dayOfYear < g_gasDateDaysPerMonth[static_cast<UByte>(isLeap)][month])
        {
            foundMonth = month;
            int previous = month ? g_gasDateDaysPerMonth[GASDate::IsLeapYear(year)][month - 1] : 0;
            dayOfMonth = dayOfYear - previous + 1;
            break;
        }
    }

    gfc_sprintf(buffer, sizeof(buffer), "%s %s %2d %02d:%02d:%02d GMT%+03d%02d %d",
                g_gasDateDayNames[(self->LDate / MsPerDay + 4) % 7], g_gasDateMonthNames[foundMonth], dayOfMonth,
                self->LTime / MsPerHour, (self->LTime % MsPerHour) / MsPerMinute,
                (self->LTime % MsPerMinute) / MsPerSecond, self->LocalOffset / MsPerHour,
                (self->LocalOffset % MsPerHour) / MsPerMinute, year);
    GASString text = fn.Env->CreateString(buffer);
    fn.Result->SetString(text);
}

const char g_gasDateClassName[] = "Date";

const GASNameFunction g_gasDateFunctionTable[] = {{"getDate", &GASDateProto::getDate},
                                                  {"getDay", &GASDateProto::getDay},
                                                  {"getFullYear", &GASDateProto::getFullYear},
                                                  {"getHours", &GASDateProto::getHours},
                                                  {"getMilliseconds", &GASDateProto::getMilliseconds},
                                                  {"getMinutes", &GASDateProto::getMinutes},
                                                  {"getMonth", &GASDateProto::getMonth},
                                                  {"getSeconds", &GASDateProto::getSeconds},
                                                  {"getTime", &GASDateProto::DateGetTime},
                                                  {"getTimezoneOffset", &GASDateProto::getTimezoneOffset},
                                                  {"getYear", &GASDateProto::getYear},
                                                  {"getUTCDate", &GASDateProto::getUTCDate},
                                                  {"getUTCDay", &GASDateProto::getUTCDay},
                                                  {"getUTCFullYear", &GASDateProto::getUTCFullYear},
                                                  {"getUTCHours", &GASDateProto::getUTCHours},
                                                  {"getUTCMilliseconds", &GASDateProto::getUTCMilliseconds},
                                                  {"getUTCMinutes", &GASDateProto::getUTCMinutes},
                                                  {"getUTCMonth", &GASDateProto::getUTCMonth},
                                                  {"getUTCSeconds", &GASDateProto::getUTCSeconds},
                                                  {"getUTCYear", &GASDateProto::getUTCYear},
                                                  {"setDate", &GASDateProto::setDate},
                                                  {"setFullYear", &GASDateProto::setFullYear},
                                                  {"setHours", &GASDateProto::setHours},
                                                  {"setMilliseconds", &GASDateProto::setMilliseconds},
                                                  {"setMinutes", &GASDateProto::setMinutes},
                                                  {"setMonth", &GASDateProto::setMonth},
                                                  {"setSeconds", &GASDateProto::setSeconds},
                                                  {"setTime", &GASDateProto::DateSetTime},
                                                  {"setYear", &GASDateProto::DateSetYear},
                                                  {"setUTCDate", &GASDateProto::setUTCDate},
                                                  {"setUTCFullYear", &GASDateProto::setUTCFullYear},
                                                  {"setUTCHours", &GASDateProto::setUTCHours},
                                                  {"setUTCMilliseconds", &GASDateProto::setUTCMilliseconds},
                                                  {"setUTCMinutes", &GASDateProto::setUTCMinutes},
                                                  {"setUTCSeconds", &GASDateProto::setUTCSeconds},
                                                  {"setUTCMonth", &GASDateProto::setUTCMonth},
                                                  {"setUTCYear", &GASDateProto::setUTCYear},
                                                  {"toString", &GASDateProto::toString},
                                                  {"valueOf", &GASDateProto::DateGetTime},
                                                  {0, 0}};

// FUNCTION: 0x009C2A70
void GASDateCtorFunction::DateUTC(const GASFnCall &fnArg)
{
    if (fnArg.NArgs >= 2)
    {
        SInt inputYear = static_cast<SInt>(fnArg.Arg(0).ToNumber(fnArg.Env));
        SInt year = (inputYear <= 99 && inputYear >= 0) ? inputYear + 1900 : inputYear;
        GASNumber dayCount = GASDate::DaysFromYear(year);
        GASNumber msCount = 0;
        SInt month = static_cast<SInt>(fnArg.Arg(1).ToNumber(fnArg.Env));
        if (month != 0)
            dayCount = g_gasDateDaysPerMonth[GASDate::IsLeapYear(year)][month - 1] + dayCount;
        if (fnArg.NArgs >= 3)
            dayCount = dayCount + (static_cast<SInt>(fnArg.Arg(2).ToNumber(fnArg.Env)) - 1);
        if (fnArg.NArgs >= 4)
            msCount = fnArg.Arg(3).ToNumber(fnArg.Env) * MsPerHour + msCount;
        if (fnArg.NArgs >= 5)
            msCount = fnArg.Arg(4).ToNumber(fnArg.Env) * MsPerMinute + msCount;
        if (fnArg.NArgs >= 6)
            msCount = fnArg.Arg(5).ToNumber(fnArg.Env) * MsPerSecond + msCount;
        if (fnArg.NArgs >= 7)
            msCount = fnArg.Arg(6).ToNumber(fnArg.Env) + msCount;
        fnArg.Result->SetNumber(dayCount * MsPerDay + msCount);
        return;
    }
    fnArg.Result->SetNumber(0);
}

// FUNCTION: 0x009C2C20 GASPrototype<GASDate,GASEnvironment>::SetConstructor

// FUNCTION: 0x009C2C90 GASDate::commonInit
void GASDate::commonInit(GASEnvironment *env)
{
    Set__proto__(env->GetSC(), env->GetPrototype(GASBuiltin_Date));
}

// FUNCTION: 0x009C2CE0 GASDate::GetObjectType

// FUNCTION: 0x009C2CF0
GASDate::GASDate(GASEnvironment *env)
{
    commonInit(env);
}

// FUNCTION: 0x009C2D20
void GASDateCtorFunction::GlobalCtor(const GASFnCall &fnArg)
{
    GPtr<GASDate> dateObj;
    if (fnArg.ThisPtr && fnArg.ThisPtr->GetObjectType() == GASObjectInterface::Object_Date)
        dateObj = static_cast<GASDate *>(fnArg.ThisPtr);
    else
        dateObj = *new GASDate(fnArg.Env);

    if (fnArg.NArgs == 1)
        dateObj->SetDate(static_cast<SInt64>(fnArg.Arg(0).ToNumber(fnArg.Env)));
    else if (fnArg.NArgs >= 2)
    {
        SInt inputYear = static_cast<SInt>(fnArg.Arg(0).ToNumber(fnArg.Env));
        SInt year = (inputYear <= 99 && inputYear >= 0) ? inputYear + 1900 : inputYear;
        SInt32 dayCount = GASDate::DaysFromYear(year);
        SInt32 msCount = 0;
        SInt month = static_cast<SInt>(fnArg.Arg(1).ToNumber(fnArg.Env));
        if (month != 0)
            dayCount += g_gasDateDaysPerMonth[GASDate::IsLeapYear(year)][month - 1];
        if (fnArg.NArgs >= 3)
            dayCount += static_cast<SInt>(fnArg.Arg(2).ToNumber(fnArg.Env)) - 1;
        if (fnArg.NArgs >= 4)
            msCount = static_cast<SInt>(fnArg.Arg(3).ToNumber(fnArg.Env)) * MsPerHour;
        if (fnArg.NArgs >= 5)
            msCount += static_cast<SInt>(fnArg.Arg(4).ToNumber(fnArg.Env)) * MsPerMinute;
        if (fnArg.NArgs >= 6)
            msCount += static_cast<SInt>(fnArg.Arg(5).ToNumber(fnArg.Env)) * MsPerSecond;
        if (fnArg.NArgs >= 7)
            msCount += static_cast<SInt>(fnArg.Arg(6).ToNumber(fnArg.Env));

        dateObj->LJDate = dayCount - GASDate::DaysFromYear(year);
        dateObj->LYear = year;
        dateObj->LTime = msCount;
        dateObj->LDate = SInt64(dayCount) * MsPerDay + msCount;
        dateObj->UpdateGMT();
        dateObj->SetDate(dateObj->Date);
    }
    else
    {
        struct __timeb64 now;
        _ftime64(&now);
        TIME_ZONE_INFORMATION zone;
        DWORD zoneId = GetTimeZoneInformation(&zone);
        LONG bias = zone.Bias;
        if (zoneId == TIME_ZONE_ID_STANDARD)
            bias += zone.StandardBias;
        else if (zoneId == TIME_ZONE_ID_DAYLIGHT)
            bias += zone.DaylightBias;
        dateObj->LocalOffset = bias * -MsPerMinute;
        dateObj->SetDate(now.time * MsPerSecond + now.millitm);
    }

    // Called as a function, Date() answers the string form of the date.
    fnArg.Result->SetAsObject(dateObj);
    fnArg.Result->SetString(fnArg.Result->ToString(fnArg.Env));
}

#endif
// FUNCTION: 0x009C3030 GASPrototype<GASDate,GASEnvironment>::GASPrototype

// FUNCTION: 0x009C3130 GASPrototype<GASDate,GASEnvironment>::GetMemberRaw

// FUNCTION: 0x009C32F0 GASPrototype<GASDate,GASEnvironment>::DoesImplement

// FUNCTION: 0x009C33C0 GASPrototype<GASDate,GASEnvironment>::AddInterface

// FUNCTION: 0x009C34D0 GASPrototype<GASDate,GASEnvironment>::~GASPrototype

const GASNameFunction GASDateCtorFunction::StaticFunctionTable[] = {{"UTC", &GASDateCtorFunction::DateUTC}, {0, 0}};

#ifndef GFC_NO_FXPLAYER_AS_DATE
// FUNCTION: 0x009C3580
GASDateProto::GASDateProto(GASStringContext *context, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASDate>(context, prototype, constructor)
{
    InitFunctionMembers(context, g_gasDateFunctionTable, prototype);
}

#endif
// FUNCTION: 0x009C35C0
GASDateCtorFunction::GASDateCtorFunction(GASStringContext *context) : GASCFunctionObject(GlobalCtor)
{
    for (int i = 0; StaticFunctionTable[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_DontEnum);
        SetConstMemberRaw(context, StaticFunctionTable[i].Name, GASValue(StaticFunctionTable[i].Function), flags);
    }
}

// FUNCTION: 0x009C3670 GASDateCtorFunction::CreateNewObject
GASObject *GASDateCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASDate(env);
}

// FUNCTION: 0x009C36A0 GASDateCtorFunction::Register
GASFunctionRef GASDateCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASDateCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASDateProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Date, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Date), GASValue(ctor));
    return ctor;
}
