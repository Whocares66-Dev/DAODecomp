#include <windows.h>
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

struct Ref
{
    int unk0, unk4;
    volatile LONG unk8;
};
struct Entry
{
    int unk0, unk4;
    void(__fastcall **unk8)(Entry *, int);
};
struct Data
{
    char pad0[0x10];
    Ref *unk10;
    Entry *unk14;
    char pad18[8];
    Entry *unk20;
    Entry *unk24;
};
// Releases three entries and a reference-counted allocation, then destroys the
// base.
// From src/ThirdParty_Scaleform/0x009179B0_FUN_009179B0.cpp
// FUNCTION: 0x009179B0
void __fastcall FUN_009179B0(Data *p)
{
    Entry *e = p->unk24;
    if (e)
        e->unk8[1](e, 0);
    e = p->unk20;
    if (e)
        e->unk8[1](e, 0);
    e = p->unk14;
    if (e)
        e->unk8[1](e, 0);
    Ref *r = p->unk10;
    if (InterlockedExchangeAdd(&r->unk8, -1) - 1 == 0)
        GMemory::Free(r);
    ((GRefCountBaseImpl *)p)->GRefCountBaseImpl::~GRefCountBaseImpl();
}
