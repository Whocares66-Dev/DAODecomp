#include <intrin.h>
// Normalizes a date/time: adds an offset to the base fields, carrying ms into days and days into years.
bool __fastcall FUN_009C0C00(int year);

static __forceinline int DaysInYear(int y) { return (FUN_009C0C00(y) ? 1 : 0) + 365; }

struct GDateTime {
    char pad0[0x30];
    __int64 base;
    int ms;
    int year;
    int day;
    char pad44[4];
    __int64 outTime;
    int outMs;
    int outYear;
    int outDay;
    int delta;

    void FUN_009C0CA0();
};

// FUNCTION: 0x009C0CA0
void GDateTime::FUN_009C0CA0()
{
    int d = delta;
    int y = year;
    int t = ms + d;
    outMs = t;
    outTime = base + d;
    outDay = day;
    outYear = y;
    if (t >= 86400000 || t < 0) {
        int k = (t + 864000000) / 86400000 - 10;
        int dd = day + k;
        outMs = t - k * 86400000;
        outDay = dd;
        int len = DaysInYear(y);
        if (dd >= len) {
            outDay = dd - len;
            outYear = y + 1;
        } else if (dd < 0) {
            outYear = y - 1;
            unsigned n = (FUN_009C0C00(y - 1) ? 1 : 0) + 365;
            _ReadWriteBarrier(); outDay = (int)(n + (unsigned)dd);
        }
    }
}

