// Candidate for 0x008EEC9F _cftoe. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <stddef.h>

typedef int errno_t;

extern "C" errno_t __cdecl _cftoe_l(double *_Value, char *_Buf, size_t _SizeInBytes, int _Dec, int _Caps, void *_Locale);

#pragma optimize("ys", on)
// FUNCTION: 0x008EEC9F
errno_t __cdecl _cftoe(double *_Value, char *_Buf, size_t _SizeInBytes, int _Dec, int _Caps)
{
    return _cftoe_l(_Value, _Buf, _SizeInBytes, _Dec, _Caps, 0);
}
