#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
// Computes the difference between values selected by the high flag bit.
// FUNCTION: 0x00990C20
float __fastcall FUN_00990C20(int* p) {
    unsigned char flag = ((unsigned)*p >> 31) & 1;
    volatile int a = flag ? *(unsigned short*)((char*)p + 0x16) : p[6];

    if (flag) {
        volatile float b = (float)*(unsigned short*)((char*)p + 0x1a);
        return (float)(int&)a - b;
    }
    volatile float b = (float)*(unsigned short*)((char*)p + 0x26);
    return (float)(int&)a - b;
}

