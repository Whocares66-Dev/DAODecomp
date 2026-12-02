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

// From src/ThirdParty_Scaleform/0x00419CF0_FUN_00419CF0.cpp
// FUNCTION: 0x00419CF0
void __fastcall FUN_00419CF0(Data *p)
{
    p->a = 0;
    p->d = 0;
    p->c = 0;
    p->b = 0;
    p->e = 0;
    p->f = 0;
    p->g = 1;
    unsigned v = p->word;
    unsigned flags = v >> 30;
    p->h = 0;
    if (!flags || (!((unsigned char)(flags >> 1) & 1) || (v & 0x3fffffff) <= 0) && !(flags & 1))
    {
        p->word = v & 0xc0000000;
        if (p->mem)
            GMemory::Free(p->mem);
        p->mem = 0;
    }
}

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
