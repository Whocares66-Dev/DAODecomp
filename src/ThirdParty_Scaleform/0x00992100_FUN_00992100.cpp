#include <intrin.h>
// Initializes the fields of an object to their default values.
// FUNCTION: 0x00992100
volatile void* __fastcall FUN_00992100(volatile int* p)
{
    _ReadWriteBarrier(); p[0] = 0; p[1] = 0; *(volatile float*)&p[4] = 0.0;
    p[2] = 0; p[3] = 0; p[5] = 0; p[6] = 0; p[7] = 0;
    *(volatile float*)&p[16] = 0.0; *(volatile float*)&p[17] = 0.0;
    p[9] = 0; *(volatile float*)&p[18] = 0.0;
    p[10] = 0; _ReadWriteBarrier(); p[11] = 0; p[12] = 0; p[13] = 0; p[14] = 0; p[15] = 0;
    p[8] = -1; p[19] = 0; p[20] = 0; *(volatile short*)&p[21] = 0;
    p[22] = 0; p[23] = 0; p[24] = -1; p[25] = 0; p[26] = 0; p[27] = 0; p[28] = 0;
    *(volatile short*)&p[29] = 0; p[30] = 0; p[31] = 0; p[32] = 0; p[33] = 0; p[34] = 0; p[35] = 0; p[36] = 0; p[37] = 0;
    *(volatile float*)&p[40] = 1.0; p[38] = 0; p[39] = 0; *(volatile char*)&p[41] = 0; *((volatile char*)&p[41]+1) = 0; p[42] = 0;
    return p;
}



