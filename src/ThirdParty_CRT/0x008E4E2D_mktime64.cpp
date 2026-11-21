// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
void _make__time64_t(int value);
// Reads the argument and invokes the JPEG helper with marker 0xd9.
// FUNCTION: 0x008E4E2D
void FUN_009FCA30(int unused)
{
    volatile int* p = &unused;
    *p;
    _make__time64_t(0x1);
    _ReadWriteBarrier();
}
