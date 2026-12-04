// FLAGS: /O2 /Ob2 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "Fesl/FeslDate.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/FeslUnknown_00421FB0.h"
#include "Fesl/FeslUnknown_004221B0.h"
#include "Fesl/ChangeRecord.h"
#include "Fesl/FeslUnknown_0041DD20.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

extern const char *DAT_00BF1084;

// FUNCTION: 0x0041CB00 Fesl::FeslDate::~FeslDate

// FUNCTION: 0x0041CCB0
Fesl::AchievementSource::AchievementSource()
{
    if (!DAT_00BF1084)
        type[0] = 0;
    else
        strncpy(type, DAT_00BF1084, sizeof(type));
    id = 0;
}

// FUNCTION: 0x0041CF00 Fesl::FeslDate::`scalar deleting destructor'

// FUNCTION: 0x0041D4A0
bool __fastcall FUN_0041D4A0(int year)
{
    if (((year % 4) == 0 && (year % 100) != 0) || ((year % 400) == 0))
    {
        return true;
    }
    return false;
}

// FUNCTION: 0x0041D4F0
inline Fesl::FeslDate::FeslDate() : month(1), day(1), year(0x7b2)
{
}

// FUNCTION: 0x0041D510
int Fesl::FeslDate::FUN_0041D510(signed char value)
{
    int limit;
    switch (month)
    {
    case 2:
        limit = FUN_0041D4A0(year) ? 29 : 28;
        break;
    case 4:
    case 6:
    case 9:
    case 11:
        limit = 30;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        limit = 31;
        break;
    default:
        return -2;
    }
    if (value > 0 && value <= static_cast<signed char>(limit))
    {
        day = value;
        return 0;
    }
    return -3;
}

// FUNCTION: 0x0041D590
int Fesl::FeslDate::FUN_0041D590(const char *text, int *month)
{
    if (!_stricmp(text, "JAN"))
    {
        *month = 1;
        return 0;
    }
    if (!_stricmp(text, "FEB"))
    {
        *month = 2;
        return 0;
    }
    if (!_stricmp(text, "MAR"))
    {
        *month = 3;
        return 0;
    }
    if (!_stricmp(text, "APR"))
    {
        *month = 4;
        return 0;
    }
    if (!_stricmp(text, "MAY"))
    {
        *month = 5;
        return 0;
    }
    if (!_stricmp(text, "JUN"))
    {
        *month = 6;
        return 0;
    }
    if (!_stricmp(text, "JUL"))
    {
        *month = 7;
        return 0;
    }
    if (!_stricmp(text, "AUG"))
    {
        *month = 8;
        return 0;
    }
    if (!_stricmp(text, "SEP"))
    {
        *month = 9;
        return 0;
    }
    if (!_stricmp(text, "OCT"))
    {
        *month = 10;
        return 0;
    }
    if (!_stricmp(text, "NOV"))
    {
        *month = 11;
        return 0;
    }
    if (!_stricmp(text, "DEC"))
    {
        *month = 12;
        return 0;
    }
    return -2;
}

// FUNCTION: 0x0041D730
const char *Fesl::FeslDate::FUN_0041D730(const int *month)
{
    switch (*month)
    {
    case 1:
        return "JAN";
    case 2:
        return "FEB";
    case 3:
        return "MAR";
    case 4:
        return "APR";
    case 5:
        return "MAY";
    case 6:
        return "JUN";
    case 7:
        return "JUL";
    case 8:
        return "AUG";
    case 9:
        return "SEP";
    case 10:
        return "OCT";
    case 11:
        return "NOV";
    case 12:
        return "DEC";
    default:
        return 0;
    }
}

// FUNCTION: 0x0041D7E0
int Fesl::FeslDate::SetDate(int newMonth, signed char newDay, short newYear)
{
    int result = SetMonth(newMonth);
    if (result != 0)
        return result;
    result = SetYear(newYear);
    if (result != 0)
        return result;
    return FUN_0041D510(newDay);
}

// FUNCTION: 0x0041D820
int Fesl::FeslDate::Parse(const char *text)
{
    char abbreviation[4] = "";
    int parsedDay;
    int parsedYear;
    int parsedMonth;
    sscanf(text, "%3s-%02d-%4d", abbreviation, &parsedDay, &parsedYear);
    int result = FUN_0041D590(abbreviation, &parsedMonth);
    if (result)
        return result;
    result = SetParsedMonth(parsedMonth);
    if (result)
        return result;
    result = SetYear(static_cast<short>(parsedYear));
    if (result)
        return result;
    return FUN_0041D510(static_cast<signed char>(parsedDay));
}

// FUNCTION: 0x0041D8C0
void Fesl::FeslDate::SetToNow()
{
    __time64_t time;
    _time64(&time);
    tm *current = _localtime64(&time);
    SetLocalDate(current->tm_mon + 1, static_cast<signed char>(current->tm_mday),
                 static_cast<short>(current->tm_year + 1900));
}

// FUNCTION: 0x0041D920
int Fesl::FeslDate::ToString(char *buffer, unsigned int size)
{
    int m = month;
    return _snprintf(buffer, size, "%3s-%d-%d", FUN_0041D730(&m), (int)day, (int)year);
}

// FUNCTION: 0x0041D9A0
Fesl::FeslDate &Fesl::FeslDate::operator=(const FeslDate &other)
{
    day = other.day;
    month = other.month;
    year = other.year;
    return *this;
}

// FUNCTION: 0x0041D9C0
inline Fesl::FeslDateTime::FeslDateTime() : hour(0), minute(0), second(0)
{
}

// FUNCTION: 0x0041D9F0
int Fesl::FeslDateTime::SetDateTime(int newMonth, signed char newDay, short newYear, unsigned char newHour,
                                    unsigned char newMinute, unsigned char newSecond)
{
    int result = SetMonth(newMonth);
    if (!result)
        result = SetYear(newYear);
    if (!result)
        result = FUN_0041D510(newDay);
    if (!result)
        result = SetHour(newHour);
    if (!result)
        result = SetMinute(newMinute);
    if (!result)
        result = SetSecond(newSecond);
    return result;
}

// FUNCTION: 0x0041DA80
int Fesl::FeslDateTime::Parse(const char *text)
{
    int parsedDay = 0;
    int parsedYear = 0;
    int parsedHour = 0;
    int parsedMinute = 0;
    int parsedSecond = 0;
    char abbreviation[4] = "";
    int parsedMonth;
    sscanf(text, "%3s-%02d-%4d %02d:%02d:%02d", abbreviation, &parsedDay, &parsedYear, &parsedHour, &parsedMinute,
           &parsedSecond);
    int result = FUN_0041D590(abbreviation, &parsedMonth);
    if (result == 0)
        result = SetDateTime(parsedMonth, static_cast<signed char>(parsedDay), static_cast<short>(parsedYear),
                             static_cast<unsigned char>(parsedHour), static_cast<unsigned char>(parsedMinute),
                             static_cast<unsigned char>(parsedSecond));
    return result;
}

// FUNCTION: 0x0041DB20
int Fesl::FeslDateTime::SetFromTime64(__int64 time)
{
    __time64_t value = time;
    tm *parts = _gmtime64(&value);
    if (parts == 0)
        return -1;
    SetDateTime(parts->tm_mon + 1, static_cast<signed char>(parts->tm_mday), static_cast<short>(parts->tm_year + 1900),
                static_cast<unsigned char>(parts->tm_hour), static_cast<unsigned char>(parts->tm_min),
                static_cast<unsigned char>(parts->tm_sec));
    return 0;
}

// FUNCTION: 0x0041DB90
__int64 Fesl::FeslDateTime::ToTime64()
{
    tm value;
    value.tm_year = year - 1900;
    value.tm_mon = month - 1;
    value.tm_mday = day;
    value.tm_hour = hour;
    value.tm_min = minute;
    value.tm_sec = second;
    value.tm_isdst = 0;
    return _mkgmtime64(&value);
}

// FUNCTION: 0x0041DBE0
int Fesl::FeslDateTime::ToString(char *buffer, unsigned int size)
{
    int m = month;
    return _snprintf(buffer, size, "%3s-%02d-%4d %02d:%02d:%02d UTC", FUN_0041D730(&m), (int)day, (int)year, (int)hour,
                     (int)minute, (int)second);
}

// FUNCTION: 0x0041DC30
Fesl::FeslDateTime &Fesl::FeslDateTime::operator=(const FeslDateTime &rhs)
{
    month = rhs.month;
    day = rhs.day;
    year = rhs.year;
    hour = rhs.hour;
    minute = rhs.minute;
    second = rhs.second;
    return *this;
}

// FUNCTION: 0x0041DC70
bool Fesl::FeslDateTime::operator<(const FeslDateTime &rhs) const
{
    if (year < rhs.year)
        return true;
    if (year == rhs.year)
    {
        if (month < rhs.month)
            return true;
        if (month == rhs.month)
        {
            if (day < rhs.day)
                return true;
            if (day == rhs.day)
            {
                if (hour < rhs.hour)
                    return true;
                if (hour == rhs.hour)
                {
                    if (minute < rhs.minute)
                        return true;
                    if (minute == rhs.minute)
                        return second < rhs.second;
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x0041DCE0
bool Fesl::FeslDateTime::operator==(const FeslDateTime &rhs) const
{
    if (year == rhs.year && month == rhs.month && day == rhs.day && hour == rhs.hour && minute == rhs.minute &&
        second == rhs.second)
        return true;
    return false;
}

// FUNCTION: 0x00420D40
__int64 FUN_00420D40()
{
    __int64 result;
    _time64(&result);
    return result;
}

// FUNCTION: 0x00421F70
Fesl::AchievementRecord::AchievementRecord()
{
    name[0] = 0;
    count = 0;
}

// FUNCTION: 0x00421FB0
Fesl::AchievementDefinitionRecord::AchievementDefinitionRecord()
{
    group[0] = 0;
}

// FUNCTION: 0x004221B0
Fesl::AchievementHistoryPacket::AchievementHistoryPacket() : ownerIdLow(0), ownerIdHigh(0), ownerType(0)
{
    text10[0] = 0;
    text30[0] = 0;
    count = 0;
}

// FUNCTION: 0x00422280
Fesl::ChangeRecord::ChangeRecord()
{
    name[0] = 0;
    type = 0;
}

// FUNCTION: 0x00422B60
bool Fesl::FeslDate::IsEqual(const DateRangeFilter *range)
{
    return range->CompareDate(this) == 0;
}

// FUNCTION: 0x00422B80
bool Fesl::FeslDate::IsLess(const DateRangeFilter *range)
{
    return range->CompareDate(this) < 0;
}

// FUNCTION: 0x00422BA0
bool Fesl::FeslDate::IsGreater(const DateRangeFilter *range)
{
    return range->CompareDate(this) > 0;
}

// FUNCTION: 0x00422BC0
void Fesl::FeslDateTime::SetToNow()
{
    __int64 now;
    _time64(&now);
    SetFromTime64(now);
}

#pragma inline_depth(0)
void EmitFeslDateComdats()
{
    Fesl::FeslDate d;
    Fesl::FeslDateTime dt;
}
#pragma inline_depth()
