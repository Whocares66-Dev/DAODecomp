#include <stdlib.h>
#include <yvals.h>

typedef void (__cdecl *ExitFunction)();
extern unsigned DAT_00C15104;
extern ExitFunction DAT_00C3EE60[10];

// The VC8 runtime built iosptrs.obj with /O1.
#pragma optimize("s", on)
// FUNCTION: 0x008E0D86
void __cdecl _Atexit(ExitFunction function)
{
    if (DAT_00C15104 == 0)
        abort();
    else
        DAT_00C3EE60[--DAT_00C15104] = function;
}
#pragma optimize("", on)
