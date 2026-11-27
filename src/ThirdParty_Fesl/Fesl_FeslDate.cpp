// FLAGS: /O2 /Ob2 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "Fesl/FeslDate.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

// FUNCTION: 0x0041CB00
Fesl::FeslDate::~FeslDate() { }

// FUNCTION: 0x0041CF00 Fesl::FeslDate::`scalar deleting destructor'

// FUNCTION: 0x0041D4A0
bool __fastcall FUN_0041D4A0(int year)
{
    if (((year % 4) == 0 && (year % 100) != 0) || ((year % 400) == 0)) {
        return true;
    }
    return false;
}

// FUNCTION: 0x0041D4F0
Fesl::FeslDate::FeslDate()
    : month(1)
    , day(1)
    , year(0x7b2)
{
}

// FUNCTION: 0x0041D730
const char* Fesl::FeslDate::FUN_0041D730(const int* month)
{
    switch (*month) {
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

// FUNCTION: 0x0041D920
int Fesl::FeslDate::ToString(char* buffer, unsigned int size)
{
    int m = month;
    return _snprintf(buffer, size, "%3s-%d-%d", FUN_0041D730(&m), (int)day, (int)year);
}

// FUNCTION: 0x0041D9A0
Fesl::FeslDate& Fesl::FeslDate::operator=(const FeslDate& other)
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
