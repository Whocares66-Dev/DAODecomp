#include "gfx/GRefCount.h"
#include "GFxLoadCSSTask.h"

void __fastcall FUN_00983360(GFxString16 *) throw();

struct Ref
{
    int unk0, unk4;
    volatile LONG refs;
};

struct Data
{
    char pad[0x10];
    Data *unk10;
};

int **__fastcall FUN_0090F280(int **);

void __fastcall FUN_0091DDC0(Data *, void *, int, int);

// From src/ThirdParty_Scaleform/0x0094F900_FUN_0094F900.cpp
// FUNCTION: 0x0094F900
GFxLoadCSSTask::GFxLoadCSSTask(GFxRCObj *a, GFxRCInner **b, GFxRCInner **c, GFxString16 s, GFxRCObj *volatile d) throw()
{
    if (a)
        a->vt->addref(a);
    p18 = a;
    p1C = *b;
    InterlockedExchangeAdd(&p1C->refs, 1);
    p20 = *c;
    InterlockedExchangeAdd(&p20->refs, 1);
    GFxRCObj *t = d;
    if (t)
    {
        t->vt->addref(t);
        t = d;
    }
    p24 = t;
    unk28 = 0;
    if (t)
        t->vt->second(t, 0);
    if (s.flag >= 5)
        FUN_00983360(&s);
}

// From src/ThirdParty_Scaleform/0x009524F0_FUN_009524F0.cpp
// FUNCTION: 0x009524F0
void GFxLoadCSSTask::FUN_009524F0()
{
    struct
    {
        int *d;
        int b;
        Ref *a;
        Ref *c;
    } v;
    v.a = unk20;
    v.b = 6;
    InterlockedExchangeAdd(&v.a->refs, 1);
    v.c = unk1C;
    InterlockedExchangeAdd(&v.c->refs, 1);

    FUN_0090F280(&v.d);
    ((void(__thiscall *)(Data *, int, int))FUN_0091DDC0)(unk18, (int)&v.d, (int)&v.b);
    typedef void(__thiscall * Callback)(void **, void *, Data *);
    ((Callback)(*(void ***)unk24)[1])(unk24, (char *)v.d + 12, unk18->unk10->unk10);
    InterlockedExchange(&unk28, 1);
    Ref *p = (Ref *)v.d;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
        GMemory::Free(p);
    p = v.c;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
        GMemory::Free(p);
    p = v.a;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
        GMemory::Free(p);
}

__forceinline void ReleaseInner(GFxRCInner *p)
{
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
        GMemory::Free(p);
}

// The body is 0x0094F9B0 (called by the deleting destructor 0x0094FA20): the
// target object, the two strings, then the owner.
GFxLoadCSSTask::~GFxLoadCSSTask() throw()
{
    if (p24)
        p24->vt->second(p24, 0);
    ReleaseInner(p20);
    ReleaseInner(p1C);
    if (p18)
        p18->vt->second(p18, 0);
}
