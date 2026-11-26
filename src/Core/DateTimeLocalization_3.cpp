#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

extern "C" unsigned long __cdecl wcstoul(const wchar_t* s, wchar_t** end, int base);

namespace DateTimeLocalization {
bool ReadColumn(unsigned int columnHash, void* outString);
bool __cdecl FormatNumber(std::wstring* number, ECBase::ECString* out, int decimals);
}

#pragma inline_depth(2)

namespace DateTimeLocalization {
bool __cdecl ReadColumn(unsigned int columnHash, void* outString);
void __cdecl ApplyDateTimeFormat(unsigned long long time, void* formatInOut);
}

// From src/Core/0x00620680_DateTimeLocalization_FormatNumber.cpp
// FUNCTION: 0x00620680
bool __cdecl DateTimeLocalization::FormatNumber(std::wstring* number, ECBase::ECString* out, int decimals)
{
    bool ok = true;
    struct { wchar_t a,b,c,d; } sep;
    ECBase::ECString* outp = out;
    ECBase::ECString s58;
    unsigned long locale = 0;
    if (ReadColumn(0xa906972, &s58)) {
        locale = wcstoul(s58.c_str(), 0, 0);
    }
    if (locale == 0) {
        locale = 0x400;
    }
    ECBase::ECString thou;
    ECBase::ECString dec;
    ReadColumn(0x2fca2941, &thou);
    ReadColumn(0xc10b603e, &dec);

    sep.a = 0;
    sep.b = 0;
    sep.c = 0;
    sep.d = 0;
    sep.a = *thou.c_str();
    sep.c = *dec.c_str();

    NUMBERFMTW fmt;
    memset(&fmt.LeadingZero, 0, sizeof(fmt) - sizeof(fmt.NumDigits));
    fmt.NumDigits = decimals;
    fmt.LeadingZero = 1;
    fmt.Grouping = 3;
    fmt.NegativeOrder = 1;
    fmt.lpThousandSep = &sep.a;
    fmt.lpDecimalSep = &sep.c;

    const wchar_t* lpValue = number->c_str();
    wchar_t buf[256];
    int n = GetNumberFormatW(locale, 0, lpValue, &fmt, buf, 0xff);
    if (n > 0) {
        outp->Assign(buf);
    } else {
        ok = false;
    }
    return ok;
}

// From src/Core/0x006208A0_DateTimeLocalization_FormatDate.cpp
// FUNCTION: 0x006208A0
void __cdecl DateTimeLocalization_FormatDate(unsigned long long time, void* outString)
{
    if (DateTimeLocalization::ReadColumn(0x10d9d04a, outString))
    {
        DateTimeLocalization::ApplyDateTimeFormat(time, outString);
    }
}
