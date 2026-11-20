#include <windows.h>
#include <xmmintrin.h>
struct GSemaphoreHolder {
    volatile LONG unk0;
    volatile LONG unk4;
    int unk8;
    unsigned unkC;
    void FUN_0041A920(LONG value);
};
void __fastcall FUN_0041A8A0(GSemaphoreHolder* self);
// Spins until the lock is acquired, then waits while tracking contenders.
// FUNCTION: 0x0041A920
void GSemaphoreHolder::FUN_0041A920(LONG value) {
    for (unsigned i = 0; i < unkC; ++i) {
        if (InterlockedCompareExchange(&unk0, value, 0) == 0) return;
        _mm_pause();
    }
    FUN_0041A8A0(this);
    do {
        InterlockedExchangeAdd(&unk4, 1);
    } while (InterlockedCompareExchange(&unk0, value, 0) != 0);
    InterlockedExchangeAdd(&unk4, -1);
}
