#include <windows.h>

typedef struct {
    virtual void vfunction0(unsigned int);
    char pad4[0x14];
    volatile LONG unk18;
} RefCountedObject;

// Decrements the reference count and destroys the object when it reaches zero.
// FUNCTION: 0x00948990
void __fastcall FUN_00948990(RefCountedObject* p)
{
    if (InterlockedExchangeAdd(&p->unk18, -1) - 1 == 0 && p)
        p->vfunction0(1);
}

