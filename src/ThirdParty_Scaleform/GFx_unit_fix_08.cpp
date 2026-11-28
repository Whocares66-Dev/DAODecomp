// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <stddef.h>
#include <windows.h>
#define _interlockedbittestandset crt_interlockedbittestandset
#define _interlockedbittestandreset crt_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include "GFxResource.h"       // verified class header (tools/adopt.py)
#include "GFxFontData.h"       // verified class header (tools/adopt.py)
#include "GFxFontResource.h"   // verified class header (tools/adopt.py)

// From src/ThirdParty_Scaleform/0x0099FD60_FUN_0099FD60.cpp
int **__fastcall FUN_0090F280(int **);
void __fastcall FUN_00924950(int *);
struct Data
{
    int a, b, c;
    int *d;
    float e;
    GFxFontResource *f;
    int g;
};
struct Context
{
    char pad[0x20];
    Data *data;
};
// Allocates a font resource and installs its wrapper.
// FUNCTION: 0x0099FD60
void __fastcall FUN_0099FD60(Context *self)
{
    GFxFontData *p = (GFxFontData *)GMemory::Alloc(0x48);
    if (p)
    {
        GRefCountBaseImpl::InitNewRefCountMem(p);
        p = ::new (p) GFxFontData;
    }
    else
        p = 0;
    GFxFontResource *r = (GFxFontResource *)GMemory::Alloc(0x2c);
    if (r)
        r = ::new (r) GFxFontResource(p, (GFxResourceBinding *)0);
    else
        r = 0;
    Data *d = (Data *)GMemory::Alloc(0x1c);
    if (d)
    {
        d->a = 1;
        d->b = 0;
        d->c = 0;
        FUN_0090F280(&d->d);
        d->e = 1.0f;
        if (r)
            ((GFxResource *)r)->AddRef();
        d->f = r;
        d->g = 0;
    }
    else
        d = 0;
    if (self->data)
        FUN_00924950((int *)self->data);
    self->data = d;
    if (r)
        ((GFxResource *)r)->Release();
    if (p)
        p->Release();
}
