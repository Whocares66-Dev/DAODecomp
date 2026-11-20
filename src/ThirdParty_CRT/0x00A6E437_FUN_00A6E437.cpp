// Candidate for 0x00A6E437 FUN_00A6E437. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

int __cdecl _towupper_l(int _C, void* _Locale);

#pragma optimize("s", on)
// FUNCTION: 0x00A6E437
int __cdecl _towupper(int _C)
{
    return _towupper_l(_C, 0);
}
#pragma optimize("", on)
