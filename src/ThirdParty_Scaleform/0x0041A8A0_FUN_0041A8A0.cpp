#include <windows.h>

struct GSemaphoreHolder {
    int unk0;
    int unk4;
    volatile LONG hSemaphore;
};

// Lazily creates the semaphore at +8; the loser of a creation race closes its handle.
// FUNCTION: 0x0041A8A0
void __fastcall FUN_0041A8A0(GSemaphoreHolder* self)
{
    if (self->hSemaphore == 0) {
        HANDLE h = CreateSemaphoreA(0, 0, 0x7fffffff, 0);
        if (InterlockedCompareExchange(&self->hSemaphore, (LONG)h, 0) != 0)
            CloseHandle(h);
    }
}
