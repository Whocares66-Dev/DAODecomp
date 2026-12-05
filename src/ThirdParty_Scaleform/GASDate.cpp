// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxDate.h"

extern const char g_gasDateClassName[];

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

#ifndef GFC_NO_FXPLAYER_AS_DATE

extern const int g_gasDateDaysPerMonth[2][12];
const char *g_gasDateDayNames[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
const char *g_gasDateMonthNames[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                       "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
extern const GASNameFunction g_gasDateFunctionTable[];

unsigned int gfc_sprintf(char *buffer, unsigned int size, const char *format, ...);

// FUNCTION: 0x009C0BF0
const char *GASDate::GetTextValue(GASEnvironment *) const
{
    return "Date";
}

// FUNCTION: 0x009C0F50
void GASDateProto::getTimezoneOffset(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    GASValue *result = fn.Result;
    double offset = (double)(self->LocalOffset / -60000);
    result->SetNumber(offset);
}

// FUNCTION: 0x009C0FD0
void GASDateProto::getMonth(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int year = self->LYear;
    int month = 0;
    int rem = year % 4;
    int day = self->LJDate;
    for (; month < 12; ++month)
    {
        int leap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
        if (day < g_gasDateDaysPerMonth[(unsigned char)leap][month])
        {
            GASValue *result = fn.Result;
            result->SetNumber((double)month);
            return;
        }
    }
    GASValue *result = fn.Result;
    result->SetNumber(-1.0);
}

// FUNCTION: 0x009C10D0
void GASDateProto::getDate(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int year = self->LYear;
    unsigned char leap = GASDate::IsLeapYear(year);
    int day = self->LJDate;
    if (day < g_gasDateDaysPerMonth[leap][0])
    {
        GASValue *result = fn.Result;
        double value = (double)(day + 1);
        result->SetNumber(value);
        return;
    }
    int month = 1;
    int rem = year % 4;
    for (; month < 12; ++month)
    {
        int l = rem == 0 && (year % 100 != 0 || year % 400 == 0);
        if (day < g_gasDateDaysPerMonth[(unsigned char)l][month])
        {
            day -= g_gasDateDaysPerMonth[leap][month - 1];
            _ReadWriteBarrier();
            GASValue *result = fn.Result;
            double value = (double)(day + 1);
            result->SetNumber(value);
            return;
        }
    }
    GASValue *result = fn.Result;
    result->SetNumber(-1.0);
}

// FUNCTION: 0x009C1220
void GASDateProto::getDay(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int days = (int)(self->LDate / 86400000);
    double day = (double)((days + 4) % 7);
    GASValue *result = fn.Result;
    result->SetNumber(day);
}

// FUNCTION: 0x009C12B0
void GASDateProto::DateGetTime(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    double time = (double)self->Date;
    GASValue *result = fn.Result;
    result->SetNumber(time);
}

// FUNCTION: 0x009C1310
void GASDateProto::getHours(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    double hours = (double)(self->LTime / 3600000);
    GASValue *result = fn.Result;
    result->SetNumber(hours);
}

// FUNCTION: 0x009C1390
void GASDateProto::getMinutes(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    GASValue *result = fn.Result;
    double minutes = (double)((self->LTime % 3600000) / 60000);
    result->SetNumber(minutes);
}

// FUNCTION: 0x009C1410
void GASDateProto::getSeconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    double seconds = (double)((self->LTime % 60000) / 1000);
    GASValue *result = fn.Result;
    result->SetNumber(seconds);
}

// FUNCTION: 0x009C1490
void GASDateProto::getMilliseconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    double milliseconds = (double)(self->LTime % 1000);
    GASValue *result = fn.Result;
    result->SetNumber(milliseconds);
}

// FUNCTION: 0x009C1500
void GASDateProto::getYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    double year = (double)(self->LYear - 1900);
    GASValue *result = fn.Result;
    result->SetNumber(year);
}

// FUNCTION: 0x009C1570
void GASDateProto::getFullYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    double year = (double)self->LYear;
    GASValue *result = fn.Result;
    result->SetNumber(year);
}

// FUNCTION: 0x009C15D0
void GASDateProto::DateSetYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int year = (int)fn.Arg(0).ToNumber(fn.Env);
        if ((unsigned)year <= 99)
            year += 1900;
        if (self->LJDate >= 60)
        {
            self->LJDate -= GASDate::IsLeapYear(self->LYear);
            self->LJDate += GASDate::IsLeapYear(year);
        }
        SInt64 date = (SInt64)(GASDate::DaysFromYear(year) + self->LJDate) * 86400000 + self->LTime;
        self->LYear = year;
        self->LDate = date;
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
        int year = (int)fn.Arg(0).ToNumber(fn.Env);
        if (self->LJDate >= 60)
        {
            self->LJDate -= GASDate::IsLeapYear(self->LYear);
            self->LJDate += GASDate::IsLeapYear(year);
        }
        self->LDate = (__int64)(GASDate::DaysFromYear(year) + self->LJDate) * 86400000 + self->LTime;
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
        int start;
        int month = (int)fn.Arg(0).ToNumber(fn.Env);
        getDate(fn);
        int day = (int)fn.Result->ToNumber(fn.Env);
        int old = self->LJDate;
        start = 0;
        if (month > 0)
            start = g_gasDateDaysPerMonth[GASDate::IsLeapYear(self->LYear)][month - 1];
        int length = g_gasDateDaysPerMonth[GASDate::IsLeapYear(self->LYear)][month] - start;
        if (day > length)
            day = length;
        self->LJDate = day + start - 1;
        self->LDate += (__int64)(self->LJDate - old) * 86400000;
        GASValue *result = fn.Result;
        result->SetUndefined();
    }
}

// FUNCTION: 0x009C1870
void GASDateProto::setDate(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int value = (int)fn.Arg(0).ToNumber(fn.Env);
        int year = self->LYear;
        int month = 0;
        int rem = year % 4;
        int day = self->LJDate;
        for (; month < 12; ++month)
        {
            int leap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
            if (day < g_gasDateDaysPerMonth[(unsigned char)leap][month])
            {
                int start = month != 0 ? g_gasDateDaysPerMonth[(unsigned char)GASDate::IsLeapYear(year)][month - 1] : 0;
                int delta = start - day + value - 1;
                self->LJDate += delta;
                self->LDate += (__int64)delta * 86400000;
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
        int value = (int)fn.Arg(0).ToNumber(fn.Env);
        int delta = (value - self->LTime / 3600000) * 3600000;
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
        int value = (int)fn.Arg(0).ToNumber(fn.Env);
        int delta = (value - (self->LTime % 3600000) / 60000) * 60000;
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
        int value = (int)fn.Arg(0).ToNumber(fn.Env);
        int delta = (value - (self->LTime % 60000) / 1000) * 1000;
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
        int value = (int)fn.Arg(0).ToNumber(fn.Env);
        int delta = value - self->LTime % 1000;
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
    int rem = year % 4;
    int day = self->JDate;
    for (; month < 12; ++month)
    {
        int leap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
        if (day < g_gasDateDaysPerMonth[(unsigned char)leap][month])
        {
            GASValue *result = fn.Result;
            result->SetNumber((double)month);
            return;
        }
    }
    GASValue *result = fn.Result;
    result->SetNumber(-1.0);
}

// FUNCTION: 0x009C1D50
void GASDateProto::getUTCDate(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int year = self->Year;
    unsigned char leap = GASDate::IsLeapYear(year);
    int day = self->JDate;
    if (day < g_gasDateDaysPerMonth[leap][0])
    {
        GASValue *result = fn.Result;
        double value = (double)(day + 1);
        result->SetNumber(value);
        return;
    }
    int month = 1;
    int rem = year % 4;
    for (; month < 12; ++month)
    {
        int isLeap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
        if (day < g_gasDateDaysPerMonth[(unsigned char)isLeap][month])
        {
            day -= g_gasDateDaysPerMonth[leap][month - 1];
            _ReadWriteBarrier();
            GASValue *result = fn.Result;
            double value = (double)(day + 1);
            result->SetNumber(value);
            return;
        }
    }
    GASValue *result = fn.Result;
    result->SetNumber(-1.0);
}

// FUNCTION: 0x009C1EA0
void GASDateProto::getUTCDay(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int day = (int)(self->Date / 86400000);
    _ReadWriteBarrier();
    GASValue *result = fn.Result;
    double value = (double)((day + 4) % 7);
    result->SetNumber(value);
}

// FUNCTION: 0x009C1F30
void GASDateProto::getUTCHours(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    double hours = (double)(self->Time / 3600000);
    GASValue *result = fn.Result;
    result->SetNumber(hours);
}

// FUNCTION: 0x009C1FB0
void GASDateProto::getUTCMinutes(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    int time = self->Time;
    int divisor = 3600000;
    _ReadWriteBarrier();
    GASValue *result = fn.Result;
    double minutes = (double)((time % divisor) / 60000);
    result->SetNumber(minutes);
}

// FUNCTION: 0x009C2030
void GASDateProto::getUTCSeconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    GASValue *result = fn.Result;
    double seconds = (double)((self->Time % 60000) / 1000);
    result->SetNumber(seconds);
}

// FUNCTION: 0x009C20B0
void GASDateProto::getUTCMilliseconds(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    double value = (double)(self->Time % 1000);
    GASValue *result = fn.Result;
    result->SetNumber(value);
}

// FUNCTION: 0x009C2120
void GASDateProto::getUTCYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    double year = (double)(self->Year - 1900);
    GASValue *result = fn.Result;
    result->SetNumber(year);
}

// FUNCTION: 0x009C2190
void GASDateProto::getUTCFullYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    double year = (double)self->Year;
    GASValue *result = fn.Result;
    result->SetNumber(year);
}

// FUNCTION: 0x009C21F0
void GASDateProto::setUTCYear(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int year = (int)fn.Arg(0).ToNumber(fn.Env);
        if ((unsigned)year <= 99)
            year += 1900;
        if (self->JDate >= 60)
        {
            self->JDate -= GASDate::IsLeapYear(self->Year);
            self->JDate += GASDate::IsLeapYear(year);
        }
        __int64 base = (__int64)(GASDate::DaysFromYear(year) + self->JDate) * 86400000 + self->Time;
        self->Year = year;
        self->Date = base;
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
        int year = (int)fn.Arg(0).ToNumber(fn.Env);
        if (self->JDate >= 60)
        {
            self->JDate -= GASDate::IsLeapYear(self->Year);
            self->JDate += GASDate::IsLeapYear(year);
        }
        self->Date = (__int64)(GASDate::DaysFromYear(year) + self->JDate) * 86400000 + self->Time;
        self->Year = year;
        self->UpdateLocal();
    }
}

inline __declspec(noinline) bool __fastcall GASDate::IsLeapYear(SInt yArg)
{
    return yArg % 4 == 0 && (yArg % 100 != 0 || yArg % 400 == 0);
}

// FUNCTION: 0x009C2380
void GASDateProto::setUTCMonth(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, Date, "Date");
    GASDate *self = static_cast<GASDate *>(fn.ThisPtr);
    if (fn.NArgs >= 1)
    {
        int month = (int)fn.Arg(0).ToNumber(fn.Env);
        int year = self->Year;
        int i = 0;
        int rem = year % 4;
        int day = self->JDate;
        for (; i < 12; ++i)
        {
            int leap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
            if (day < g_gasDateDaysPerMonth[(unsigned char)leap][i])
            {
                int leap2 = GASDate::IsLeapYear(year);
                int delta = g_gasDateDaysPerMonth[leap2][month] - g_gasDateDaysPerMonth[leap2][i];
                self->JDate += delta;
                self->Date += (__int64)delta * 86400000;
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
        int value = (int)fn.Arg(0).ToNumber(fn.Env);
        int year = self->Year;
        int i = 0;
        int rem = year % 4;
        int day = self->JDate;
        for (; i < 12; ++i)
        {
            int leap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
            if (day < g_gasDateDaysPerMonth[(unsigned char)leap][i])
            {
                int start = i ? g_gasDateDaysPerMonth[(unsigned char)GASDate::IsLeapYear(year)][i - 1] : 0;
                int delta = start - day + value - 1;
                self->JDate += delta;
                self->Date += (__int64)delta * 86400000;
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
        int value = (int)fn.Arg(0).ToNumber(fn.Env);
        int delta = (value - self->Time / 3600000) * 3600000;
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
        int value = (int)fn.Arg(0).ToNumber(fn.Env);
        int delta = (value - (self->Time % 3600000) / 60000) * 60000;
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
        int value = (int)fn.Arg(0).ToNumber(fn.Env);
        int delta = (value - (self->Time % 60000) / 1000) * 1000;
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
        int value = (int)fn.Arg(0).ToNumber(fn.Env);
        int delta = value - self->Time % 1000;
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
    int date = 0;
    int rem = year % 4;
    for (; month < 12; ++month)
    {
        int day = self->LJDate;
        int leap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
        if (day < g_gasDateDaysPerMonth[(unsigned char)leap][month])
        {
            foundMonth = month;
            int previous = month ? g_gasDateDaysPerMonth[GASDate::IsLeapYear(year)][month - 1] : 0;
            date = day - previous + 1;
            break;
        }
    }

    gfc_sprintf(buffer, sizeof(buffer), "%s %s %2d %02d:%02d:%02d GMT%+03d%02d %d",
                g_gasDateDayNames[(self->LDate / 86400000 + 4) % 7], g_gasDateMonthNames[foundMonth], date,
                self->LTime / 3600000, (self->LTime % 3600000) / 60000, (self->LTime % 60000) / 1000,
                self->LocalOffset / 3600000, (self->LocalOffset % 3600000) / 60000, year);
    GASString text = fn.Env->CreateString(buffer);
    fn.Result->SetString(text);
}

// FUNCTION: 0x009C2C20 GASPrototype<GASDate,GASEnvironment>::SetConstructor
template bool GASPrototype<GASDate, GASEnvironment>::SetConstructor(GASStringContext *, const GASValue &);

// FUNCTION: 0x009C2C90 GASDate::commonInit
void GASDate::commonInit(GASEnvironment *env)
{
    Set__proto__(env->GetSC(), env->GetPrototype(GASBuiltin_Date));
}

// FUNCTION: 0x009C2CE0 GASDate::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASDateGetObjectType(const GASDate *p)
{
    return p->GASDate::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009C2CF0
GASDate::GASDate(GASEnvironment *env)
{
    commonInit(env);
}

// FUNCTION: 0x009C34D0 GASPrototype<GASDate,GASEnvironment>::~GASPrototype
template GASPrototype<GASDate, GASEnvironment>::~GASPrototype();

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
    GASStringContext *__restrict saved = context;
    GASObjectInterface *__restrict object = this;
    for (int i = 0; StaticFunctionTable[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_DontEnum);
        object->SetConstMemberRaw(saved, StaticFunctionTable[i].Name, GASValue(StaticFunctionTable[i].Function), flags);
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

const GASNameFunction GASDateCtorFunction::StaticFunctionTable[] = {{"UTC", &GASDateCtorFunction::DateUTC}, {0, 0}};
