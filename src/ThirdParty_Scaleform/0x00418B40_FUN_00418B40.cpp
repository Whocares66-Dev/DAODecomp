#include <windows.h>

class GWaitable {
public:
    class HandlerArray {
    public:
        void CallWaitHandlers();
        void Release();
    };
};
unsigned int __fastcall FUN_004188F0(volatile long*, void*, unsigned int);
long __fastcall FUN_00418920(volatile long*, void*, long);

// Updates the waitable state and calls its wait handlers.
// FUNCTION: 0x00418B40
void __fastcall FUN_00418B40(int* p)
{
    GWaitable::HandlerArray* a = (GWaitable::HandlerArray*)p[4];
    GWaitable::HandlerArray* handlers = 0;
    if (a) {
        InterlockedExchangeAdd((volatile long*)a, 1);
        handlers = a;
    }
    ((unsigned int (__thiscall *)(volatile long*, unsigned int))FUN_004188F0)((volatile long*)(p + 6), -2);
    ((long (__thiscall *)(volatile long*, long))FUN_00418920)((volatile long*)(p + 6), 2);
    ((void (__fastcall *)(int*, int))((int*)p[2])[1])(p, 0);
    if (handlers) {
        handlers->CallWaitHandlers();
        handlers->Release();
    }
}

