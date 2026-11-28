#include <stdlib.h>
// Clears and releases the owned allocation and resets its two adjacent fields.
// FUNCTION: 0x008A84F0
void __fastcall FUN_008A84F0(void **param_1, int)
{
    if (*param_1 != 0)
    {
        free(*param_1);
    }
    param_1[0] = 0;
    param_1[1] = 0;
    param_1[2] = 0;
}
