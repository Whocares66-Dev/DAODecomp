#include "gfx/GMemory.h"

typedef struct
{
    volatile unsigned a, b, c, d, e, f, g;
    void *mem;
    unsigned h;
    volatile unsigned word;
} Data;
// Clears fields and releases the owned allocation when its flags permit.

typedef struct
{
    void **vtable;
} Object;
extern Object *DAT_00C1D9B8;

// Tests an object's virtual predicate and forwards it to the global handler.

// From src/ThirdParty_Scaleform/0x0041B870_FUN_0041B870.cpp
// FUNCTION: 0x0041B870
int __stdcall FUN_0041B870(Object *object)
{
    if (object && ((bool(__thiscall *)(Object *))object->vtable[2])(object) && DAT_00C1D9B8)
        return ((int(__thiscall *)(Object *, Object *))DAT_00C1D9B8->vtable[1])(DAT_00C1D9B8, object);
    return 0;
}

// From src/ThirdParty_Scaleform/0x0041B8B0_FUN_0041B8B0.cpp
// FUNCTION: 0x0041B8B0
int __stdcall FUN_0041B8B0(Object *object)
{
    if (object && ((bool(__thiscall *)(Object *))object->vtable[2])(object) && DAT_00C1D9B8)
        return ((int(__thiscall *)(Object *, Object *))DAT_00C1D9B8->vtable[3])(DAT_00C1D9B8, object);
    return 0;
}
