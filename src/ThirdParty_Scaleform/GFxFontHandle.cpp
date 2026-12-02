#include "GFxResource.h"
#include "gfx/GRefCount.h"
#include <windows.h>

int **__fastcall FUN_0090F280(int **);
int __stdcall FUN_0090F000(char *, char *);
struct StringField
{
    void FUN_0090F6E0(char *);
};
// Initializes the object, retains two references, and optionally sets its
// string.

class ScaleformWrapper
{
  public:
    void FUN_0099ED30(int);
};

// Releases referenced resources and frees the object when its reference count
// reaches zero.

struct GFxFontHandleRefData
{
    int unk0, unk4;
    LONG unk8;
};
typedef struct
{
    int unk0, unk4, unk8;
    GFxFontHandleRefData *unkC;
    float unk10;
    GFxResource *unk14;
    GFxResource *unk18;
    void *FUN_0099DE80(const void *);
} Object;
// Copies fields and increments the references held by the source object.

// From src/ThirdParty_Scaleform/0x009204C0_FUN_009204C0.cpp
// FUNCTION: 0x009204C0
void *__fastcall FUN_009204C0(void *p, void *, int a, GFxResource *b, char *c, int d, GFxResource *e)
{
    int *q = (int *)p;
    q[0] = 1;
    q[1] = a;
    q[2] = d;
    FUN_0090F280((int **)(q + 3));
    *(float *)(q + 4) = 1.0f;
    if (b)
        b->AddRef();
    q[5] = (int)b;
    if (e)
        e->AddRef();
    q[6] = (int)e;
    if (c)
    {
        void *obj = *(void **)((char *)b + 12);
        char *s = (*(char *(__thiscall **)(void *))(*(int *)obj + 0x38))(obj);
        if (FUN_0090F000(s, c))
            ((StringField *)(q + 3))->FUN_0090F6E0(c);
    }
    return p;
}

// From src/ThirdParty_Scaleform/0x00924950_FUN_00924950.cpp
// FUNCTION: 0x00924950
void __fastcall FUN_00924950(int *p)
{
    if (--p[0] == 0)
    {
        if (p[1])
            ((ScaleformWrapper *)p[1])->FUN_0099ED30((int)p);
        if (p[6])
            ((GFxResource *)p[6])->Release();
        if (p[5])
            ((GFxResource *)p[5])->Release();
        int *q = (int *)p[3];
        if (InterlockedExchangeAdd((LONG *)(q + 2), -1) - 1 == 0)
            GMemory::Free(q);
        GMemory::Free(p);
    }
}

// From src/ThirdParty_Scaleform/0x0099DE80_FUN_0099DE80.cpp
// FUNCTION: 0x0099DE80
void *Object::FUN_0099DE80(const void *p)
{
    const Object *src = (const Object *)p;
    unk0 = 1;
    unk4 = src->unk4;
    unk8 = src->unk8;
    unkC = src->unkC;
    InterlockedExchangeAdd(&unkC->unk8, 1);
    unk10 = src->unk10;
    if (src->unk14)
        src->unk14->AddRef();
    unk14 = src->unk14;
    if (src->unk18)
        src->unk18->AddRef();
    unk18 = src->unk18;
    return this;
}
