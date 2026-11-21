// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
void FUN_009FC290(int value);
// Reads the argument and invokes the JPEG helper with marker 0xd9.
// FUNCTION: 0x009FCA30
void FUN_009FCA30(int unused)
{
    volatile int* p = &unused;
    *p;
    FUN_009FC290(0xd9);
    _ReadWriteBarrier();
}
