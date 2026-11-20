#include <intrin.h>
void __fastcall FUN_00443630(void*, __int64, __int64);
// Forwards a context pointer and two 64-bit stack arguments to FUN_00443630.
// FUNCTION: 0x004437C0
void __fastcall FUN_004437C0(void* context, __int64 a, __int64 b)
{
    FUN_00443630(context, a, b);
    _ReadWriteBarrier();
}
