#include <intrin.h>
extern int DAT_00C3FAD4;
extern int (*volatile *DAT_00C4DAE4)();
extern int FUN_00908ED7();
// Initializes the LCD interface when available.
// FUNCTION: 0x00908F6F
int FUN_00908F6F()
{
    if (DAT_00C3FAD4)
        return 0x4df;
    if (FUN_00908ED7())
    {
        DAT_00C3FAD4 = 1;
        _ReadWriteBarrier();
        int (*f)() = *DAT_00C4DAE4;
        return f();
    }
    return 0x6ba;
}
