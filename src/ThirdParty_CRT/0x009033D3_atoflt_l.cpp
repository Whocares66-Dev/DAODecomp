struct LocaleArg { void* p; };
struct ThreadData { char pad[0x70]; int flags; };
struct _LocaleUpdate {
    int locale[2];
    ThreadData* thread;
    char updated;
    _LocaleUpdate(void*);
    ~_LocaleUpdate() { if (updated) thread->flags &= ~2; }
};
struct _LDBL12 { short data[6]; };
extern "C" int __cdecl __strgtold12_l(_LDBL12*, char**, const char*, int, int, int, int, _LocaleUpdate*);
extern "C" int __cdecl __ld12tof(_LDBL12*, double*);
#pragma optimize("a", on)
#pragma optimize("s", on)
__forceinline int convert(void* const& locale, const char* str, double* result) {
    _LocaleUpdate update(locale);
    _LDBL12 value;
    char* end;
    int flags = __strgtold12_l(&value, &end, str, 0, 0, 0, 0, &update);
    int status = __ld12tof(&value, result);
    if (!(flags & 3)) {
        if (status == 1) return 3;
        if (status == 2) return 4;
    } else {
        if (flags & 1) return 4;
        if (flags & 2) return 3;
    }
    return 0;
}










// FUNCTION: 0x009033D3
int __cdecl _atoflt_l(double* result, const char* str, LocaleArg locale) { return convert(locale.p, str, result); }




