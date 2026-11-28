namespace GMemory
{
void __stdcall Free(void *);
}
struct EntryObject
{
    virtual void unk0();
    virtual void unk4(int, int, int, int);
    virtual void unk8(int, int, int, int);
    int unk4field;
    void *unk8field;
};
struct Ref
{
    int count;
    char flag;
};
struct Entry
{
    Ref *ref;
    EntryObject *object;
};
struct Context
{
    char pad[0x67c];
    Entry *entries;
    unsigned count;
};
typedef void(__fastcall *Fn)(EntryObject *, int);
typedef void(__thiscall *Fn0)(EntryObject *);
// Dispatches an event to each live entry, releasing expired references.
// From src/ThirdParty_Scaleform/0x009B3DE0_FUN_009B3DE0.cpp
// FUNCTION: 0x009B3DE0
void __fastcall FUN_009B3DE0(Context *self, void *, int a, short b, int c, int d, int kind)
{
    unsigned count = self->count;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *e = &self->entries[i];
        if (e->object && !e->ref->flag)
        {
            Ref *ref = e->ref;
            if (ref && --ref->count == 0)
                GMemory::Free(ref);
            e->ref = 0;
            e->object = 0;
        }
        EntryObject *p = e->object;
        if (p)
        {
            ((Fn0 *)((void **)p->unk8field))[0](p);
            ((Fn0 *)((void **)p->unk8field))[0](p);
            ((Fn *)((void **)p->unk8field))[1](p, 0);
            if (kind == 5)
                p->unk4(a, b, c, d);
            else if (kind == 6)
            {
                typedef void(__thiscall * Call)(EntryObject *, int, int, int, int);
                Call f = (*(Call **)p)[2];
                f(p, a, b, (volatile int &)c, d);
            }
            ((Fn *)((void **)p->unk8field))[1](p, 0);
        }
    }
}

#include <windows.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
namespace GMemory
{
void __stdcall Free(void *);
}
struct Data
{
    int unk0, unk4;
    volatile long refs;
};
struct Object
{
    Data *data;
    Object *FUN_0090F2A0(const char *);
};
struct RefObj
{
    char *text;
    int unk4, unk8, refs;
    void FUN_009802B0();
};
struct Name
{
    RefObj *ref;
};
RefObj **__fastcall FUN_00983980(const GASValue *, void *, Name *, GASEnvironment *, int);
struct GASObject
{
    void FUN_009ADF20(GASEnvironment *, bool);
};
struct State
{
    char pad0[8];
    GASObjectInterface *object;
    char padC[12];
    GASEnvironment *context;
    bool FUN_00982E20(int);
    void FUN_00982E40(const char *, int, int);
    GASValue *FUN_00983430(unsigned);
};
bool __cdecl FUN_009BC620(GASEnvironment *, GASObjectInterface *, Object *);
// Loads variables and reports whether loading succeeded.
// From src/ThirdParty_Scaleform/0x009BCC40_FUN_009BCC40.cpp
// FUNCTION: 0x009BCC40
void FUN_009BCC40(State *state)
{
    if (!state->FUN_00982E20(27))
    {
        state->FUN_00982E40("LoadVars", 0, 0);
        return;
    }
    GASObject *object = state->object ? (GASObject *)((char *)state->object - 16) : 0;
    Object first;
    union {
        Name temp;
        Object second;
    };
    first.FUN_0090F2A0((*((RefObj * *(__thiscall *)(const GASValue *, Name *, GASEnvironment *, int))
                              FUN_00983980)(state->FUN_00983430(0), &temp, state->context, -1))
                           ->text);
    {
        RefObj *p = temp.ref;
        if (--p->refs == 0)
            p->FUN_009802B0();
    }
    Name name;

    second.FUN_0090F2A0((*((RefObj * *(__thiscall *)(const GASValue *, Name *, GASEnvironment *, int))
                               FUN_00983980)(state->FUN_00983430(0), &name, state->context, -1))
                            ->text);
    object->FUN_009ADF20(
        state->context,
        FUN_009BC620(state->context, object ? (GASObjectInterface *)((char *)object + 16) : 0, &second));
    {
        Data *p = second.data;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
    }
    {
        RefObj *p = name.ref;
        if (--p->refs == 0)
            p->FUN_009802B0();
    }
    {
        Data *p = first.data;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
            GMemory::Free(p);
    }
}
