extern "C" int* __cdecl _errno();
extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern int DAT_00C1629C;

#pragma optimize("gsy", on)
static __forceinline void invalid_parameter_noinfo() {
    _invalid_parameter(0, 0, 0, 0, 0);
}

// FUNCTION: 0x008F62A7
int _get_daylight(int* daylight) {
    if (!(daylight != 0)) {
        *_errno() = 0x16;
        invalid_parameter_noinfo();
        return 0x16;
    }
    *daylight = DAT_00C1629C;
    return 0;
}
