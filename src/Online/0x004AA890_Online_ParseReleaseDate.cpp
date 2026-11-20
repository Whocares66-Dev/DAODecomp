#include <stdio.h>
#include <time.h>

namespace std {
struct wstring {
    int alval;
    union {
        wchar_t* _Ptr;
        int _Buf[4];
    } _Bx;
    unsigned _Mysize;
    unsigned _Myres;
    const wchar_t* c_str() const {
        return 8 <= _Myres ? _Bx._Ptr : (const wchar_t*)_Bx._Buf;
    }
};
}

namespace DateTimeLocalization {
void __cdecl FormatDate(unsigned long long time, std::wstring& outString);
}

namespace Online {

// FUNCTION: 0x004AA890
void __cdecl ParseReleaseDate(std::wstring& dateText) {
    int day;
    int month;
    int year;
    if (swscanf_s(dateText.c_str(), L"%d/%d/%d", &day, &month, &year) == 3) {
        tm t = {};
        t.tm_mon = month - 1;
        t.tm_mday = day;
        t.tm_year = year - 1900;
        __time64_t time = _mktime64(&t);
        if (time >= 0) {
            DateTimeLocalization::FormatDate(time, dateText);
        }
    }
}

}
