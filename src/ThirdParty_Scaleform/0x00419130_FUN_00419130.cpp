#include <windows.h>

// Decrements the reference count and destroys the object when it reaches zero.
// FUNCTION: 0x00419130
void __fastcall FUN_00419130(int* object)
{
    if (InterlockedExchangeAdd((LONG*)(object + 1), -1) - 1 == 0 && object)
        ((void (__thiscall *)(int*, int))(*(void***)object)[0])(object, 1);
}
