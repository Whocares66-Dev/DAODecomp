#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

extern "C" unsigned long __cdecl wcstoul(const wchar_t* s, wchar_t** end, int base);

class DateTimeLocalization {
public:
    static bool ReadColumn(unsigned int columnHash, void* outString);
    static bool __cdecl FormatNumber(std::wstring* number, ECBase::ECString* out, int decimals);
};

#pragma inline_depth(1)
// FUNCTION: 0x00620680
bool __cdecl DateTimeLocalization::FormatNumber(std::wstring* number, ECBase::ECString* out, int decimals)
{
    bool ok = true;
    struct { wchar_t a,b,c,d; } sep;
    ECBase::ECString* outp = out;
    ECBase::ECString s58;
    unsigned long locale = 0;
    if (ReadColumn(0xa906972, &s58)) {
        locale = wcstoul((s58._Myres >= 8 ? s58.heap : s58.buffer), 0, 0);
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
    sep.a = *(thou._Myres >= 8 ? thou.heap : thou.buffer);
    sep.c = *(dec._Myres >= 8 ? dec.heap : dec.buffer);

    NUMBERFMTW fmt;
    memset(&fmt.LeadingZero, 0, sizeof(fmt) - sizeof(fmt.NumDigits));
    fmt.NumDigits = decimals;
    fmt.LeadingZero = 1;
    fmt.Grouping = 3;
    fmt.NegativeOrder = 1;
    fmt.lpThousandSep = &sep.a;
    fmt.lpDecimalSep = &sep.c;

    const wchar_t* lpValue = (number->_Myres >= 8 ? number->heap : number->buffer);
    wchar_t buf[256];
    int n = GetNumberFormatW(locale, 0, lpValue, &fmt, buf, 0xff);
    if (n > 0) {
        outp->Assign(buf);
    } else {
        ok = false;
    }
    return ok;
}


