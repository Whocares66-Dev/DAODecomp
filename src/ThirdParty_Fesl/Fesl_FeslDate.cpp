// FLAGS: /O2 /Ob2 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "Fesl/FeslDate.h"
#include "Fesl/FeslUnknown_0041DD20.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

// FUNCTION: 0x0041CB00
Fesl::FeslDate::~FeslDate()
{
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
Fesl::FeslDate::FeslDate() : month(1), day(1), year(0x7b2)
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

// FUNCTION: 0x00420D40
__int64 FUN_00420D40()
{
    __int64 result;
    _time64(&result);
    return result;
}

// FUNCTION: 0x00422B60
bool Fesl::FeslDate::IsEqual(const FeslUnknown_0041DD20 *range)
{
    return range->FUN_0041DD20(this) == 0;
}

// FUNCTION: 0x00422B80
bool Fesl::FeslDate::IsLess(const FeslUnknown_0041DD20 *range)
{
    return range->FUN_0041DD20(this) < 0;
}

// FUNCTION: 0x00422BA0
bool Fesl::FeslDate::IsGreater(const FeslUnknown_0041DD20 *range)
{
    return range->FUN_0041DD20(this) > 0;
}
