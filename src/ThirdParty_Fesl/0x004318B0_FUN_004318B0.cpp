#include <time.h>
class FeslClock { public: int FUN_0041DB20(__time64_t); };
// Computes an adjusted clock value from the current UTC and local time.
// FUNCTION: 0x004318B0
FeslClock* __fastcall FUN_004318B0(char* self) {
    __time64_t now = _time64(0);
    tm utc = *_gmtime64(&now);
    __time64_t local = _mktime64(&utc);
    int offset = (int)_difftime64(local, now);
    __int64 result = *(__int64*)(self + 0xa0) - offset + now;
    if (utc.tm_isdst) result += 3600;
    FeslClock* clock = (FeslClock*)(self + 0x94);
    clock->FUN_0041DB20(result);
    return clock;
}
