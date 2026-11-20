extern "C" int sscanf(const char*, const char*, ...);
namespace Fesl {
struct FeslDate {
    char month;
    char day;
    short year;
    int FUN_0041D590(char* mon, int* out);
    int FUN_0041D510(signed char day);
    __forceinline int SetMonth(int m) {
        if (m > 0 && m < 13) { month = (char)m; return 0; }
        return -2;
    }
    __forceinline int SetYear(short y) {
        if (y >= 1900) { year = y; return 0; }
        return -4;
    }
    virtual int FUN_0041D820(const char* s);
};
// Parses "Mon-DD-YYYY" into the date.
// FUNCTION: 0x0041D820
int FeslDate::FUN_0041D820(const char* s)
{
    char mon[4] = "";
    int day;
    int year;
    int m;
    sscanf(s, "%3s-%02d-%4d", mon, &day, &year);
    int r = FUN_0041D590(mon, &m);
    if (r) return r;
    r = SetMonth(m);
    if (r) return r;
    r = SetYear((short)year);
    if (r) return r;
    return FUN_0041D510((signed char)day);
}
}
