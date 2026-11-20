struct tm;
typedef long long __time64_t;
extern tm* __cdecl __getgmtimebuf();
extern int __cdecl _localtime64_s(tm*, const __time64_t*);

#pragma optimize("s", on)
// FUNCTION: 0x008E45EB
tm* __cdecl _localtime64(const __time64_t* time)
{
    tm* buffer = __getgmtimebuf();
    if (buffer == 0)
        return 0;
    return _localtime64_s(buffer, time) == 0 ? buffer : 0;
}

