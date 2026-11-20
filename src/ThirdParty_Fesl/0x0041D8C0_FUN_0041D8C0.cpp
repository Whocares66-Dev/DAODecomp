#include <time.h>
namespace Fesl {
class FeslDate { public: char pad0[4]; char month; char pad5; short year; void FUN_0041D510(char); void vfunction3();
__forceinline void SetDate(int m, char d, short y) { if ((unsigned)(m-1) <= 11) { month = (char)m; if (y >= 1900) { year = y; FUN_0041D510(d); } } }
};
}
extern "C" __int64 __cdecl _time64(__int64*);
extern "C" tm* __cdecl _localtime64(const __int64*);
// Sets the date from the local system time.
// FUNCTION: 0x0041D8C0 Fesl::FeslDate::vfunction3
void Fesl::FeslDate::vfunction3() {
    __int64 time;
    _time64(&time);
    tm* current = _localtime64(&time);
    SetDate(current->tm_mon + 1, (char)current->tm_mday, (short)(current->tm_year + 1900));
}


