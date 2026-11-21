#include <windows.h>

namespace std {
class wstring {
public:
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } storage;
    int size;
    unsigned int capacity;
    wstring();
    ~wstring();
    const wchar_t* Chars() const { return capacity >= 8 ? storage.ptr : storage.buf; }
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

extern "C" unsigned long __cdecl wcstoul(const wchar_t* s, wchar_t** end, int base);

class DateTimeLocalization {
public:
    static bool ReadColumn(unsigned int columnHash, void* outString);
    static bool __cdecl FormatNumber(std::wstring* number, ECBase::ECString* out, int decimals);
};

// FUNCTION: 0x00620680
bool __cdecl DateTimeLocalization::FormatNumber(std::wstring* number, ECBase::ECString* out, int decimals)
{
    bool ok = true;
    struct { wchar_t a,b,c,d; } sep;
    ECBase::ECString* outp = out;
    std::wstring s58;
    unsigned long locale = 0;
    if (ReadColumn(0xa906972, &s58)) {
        locale = wcstoul(s58.Chars(), 0, 0);
    }
    if (locale == 0) {
        locale = 0x400;
    }
    std::wstring thou;
    std::wstring dec;
    ReadColumn(0x2fca2941, &thou);
    ReadColumn(0xc10b603e, &dec);

    sep.a = 0;
    sep.b = 0;
    sep.c = 0;
    sep.d = 0;
    sep.a = *thou.Chars();
    sep.c = *dec.Chars();

    NUMBERFMTW fmt;
    memset(&fmt.LeadingZero, 0, sizeof(fmt) - sizeof(fmt.NumDigits));
    fmt.NumDigits = decimals;
    fmt.LeadingZero = 1;
    fmt.Grouping = 3;
    fmt.NegativeOrder = 1;
    fmt.lpThousandSep = &sep.a;
    fmt.lpDecimalSep = &sep.c;

    const wchar_t* lpValue = number->Chars();
    wchar_t buf[256];
    int n = GetNumberFormatW(locale, 0, lpValue, &fmt, buf, 0xff);
    if (n > 0) {
        outp->Assign(buf);
    } else {
        ok = false;
    }
    return ok;
}


