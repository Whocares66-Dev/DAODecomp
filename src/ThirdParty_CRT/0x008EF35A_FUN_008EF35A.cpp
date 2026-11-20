extern "C" int __cdecl _cfltcvt_l(double*, char*, unsigned, int, int, int, void*);
#pragma optimize("s", on)
#pragma optimize("y", off)
// Forwards conversion to the locale-aware routine with the default locale.
// FUNCTION: 0x008EF35A
int __cdecl FUN_008EF35A(double* a, char* b, unsigned c, int d, int e, int f) {
    return _cfltcvt_l(a, b, c, d, e, f, 0);
}



