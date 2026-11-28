#include "gfx/GMemory.h"
#include <windows.h>
#include <math.h>
#include <stddef.h>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Ref
{
    int unk0, unk4;
    LONG refs;
};

struct Payload
{
    int unk0;
    Ref *ref;
    unsigned hash;
    int unkC;
};

struct Entry
{
    int next;
    Payload payload;
};

struct TableData
{
    unsigned count, mask;
    Entry entries[1];
};

void __fastcall FUN_009AA970(TableData **);

struct Table
{
    TableData *data;
    void FUN_009AB640(unsigned size);
    void FUN_009AB8E0(const Payload &payload, unsigned hash);
};

// Resizes the hash table and reinserts occupied entries using their stored
// hashes.
// From src/ThirdParty_Scaleform/0x009AB640_FUN_009AB640.cpp
// FUNCTION: 0x009AB640
void Table::FUN_009AB640(unsigned size)
{
    if (size <= 0u)
    {
        FUN_009AA970(&data);
        return;
    }

    unsigned capacity;
    if (size < 8)
    {
        capacity = 8;
    }
    else
    {
        float exponent = (float)log((float)(size - 1));
        exponent = (float)(exponent / 0.6931471824645996);
        exponent = (float)(exponent + 1.0);
        capacity = 1u << (unsigned)exponent;
    }

    Table replacement = {0};
    TableData *&newTable = replacement.data;
    newTable = (TableData *)GMemory::Alloc(capacity * sizeof(Entry) + offsetof(TableData, entries));
    newTable->count = 0;
    newTable->mask = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i)
    {
        newTable->entries[i].next = -2;
    }

    if (data)
    {
        unsigned mask = data->mask;
        for (unsigned i = 0; i <= mask; ++i)
        {
            Entry *entry = &data->entries[i];
            if (entry->next != -2)
            {
                const Payload &payload = entry->payload;
                unsigned hash = payload.hash;
                replacement.FUN_009AB8E0(payload, hash);
                Ref *ref = entry->payload.ref;
                if (InterlockedExchangeAdd(&ref->refs, -1) - 1 == 0)
                {
                    GMemory::Free(ref);
                }
                entry->next = -2;
            }
        }
        GMemory::Free(data);
    }

    data = newTable;
    _ReadWriteBarrier();
    newTable = 0;
    FUN_009AA970(&newTable);
}

struct Value
{
    unsigned char type;
    unsigned char unk1;
    short unk2;
    int unk4, unk8, unkC;
    void FUN_00983360();
};
struct RefThingCtor;
struct ScaleformObject
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual bool v13(void *, void *, Value *);
};
struct RefThingCtor
{
    ScaleformObject *FUN_00983240(void *);
};
struct Compare
{
    int FUN_009B73F0(Value *, Value *);
    char unk[28];
};
__forceinline int DoCompare(Compare *c, Value *a, Value *b)
{
    return c->FUN_009B73F0(a, b);
}
struct Context
{
    char pad0[4];
    void **unk4;
    char *unk8;
    int unkC;
    Compare *unk10;
    unsigned unk14;
    int FUN_009B7880(RefThingCtor *, RefThingCtor *);
};
// Compares two values across the configured fields.
// From src/ThirdParty_Scaleform/0x009B7880_FUN_009B7880.cpp
// FUNCTION: 0x009B7880
int Context::FUN_009B7880(RefThingCtor *a, RefThingCtor *b)
{
    Value empty;
    empty.type = 0;
    if (!a)
        a = (RefThingCtor *)&empty;
    if (!b)
        b = (RefThingCtor *)&empty;
    void *context = unk8 + 0x78;
    for (unsigned i = 0; i < unk14; ++i)
    {
        ScaleformObject *x = a->FUN_00983240(unk8);
        ScaleformObject *y = b->FUN_00983240(unk8);
        if (x && y)
        {
            Value vx, vy;
            vx.type = 0;
            vy.type = 0;
            void *field = (char *)*unk4 + i * 4;
            if (x->v13(context, field, &vx) && y->v13(context, field, &vy))
            {
                int result = DoCompare(&unk10[i], &vx, &vy);
                if (result)
                {
                    if (vy.type >= 5)
                        vy.FUN_00983360();
                    if (vx.type >= 5)
                        vx.FUN_00983360();
                    if (empty.type >= 5)
                        empty.FUN_00983360();
                    return result;
                }
            }
            if (vy.type >= 5)
                vy.FUN_00983360();
            if (vx.type >= 5)
                vx.FUN_00983360();
        }
    }
    if (empty.type >= 5)
        empty.FUN_00983360();
    return 0;
}

#include "gfx/GMemory.h"
struct RefThing;
struct RefThingCtor;
struct GASEnvironment;
struct Object;
struct Dispatch
{
    void(__thiscall *addref)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Interface;
struct InterfaceVtable
{
    void *a;
    void *b;
    int(__thiscall *type)(Interface *);
};
struct Interface
{
    InterfaceVtable *vtable;
};
struct Object
{
    int unk0, unk4;
    Dispatch *unk8;
    int unkC;
    Interface iface;
};
struct GASValue
{
    void FUN_00984200(Object *);
};
struct ScaleformContext
{
    RefThing *FUN_00935650(RefThingCtor *);
};
struct State
{
    int unk0;
    GASValue *unk4;
    Interface *unk8;
    int pad[3];
    ScaleformContext *unk18;
    int unk1C;
    char *FUN_00983430(unsigned);
};
char *__fastcall FUN_00983430(State *, void *, unsigned);
struct RefHolder
{
    void FUN_009B9E50(RefThing *);
};
struct GASColorObject
{
    char pad[0x38];
    GASColorObject(GASEnvironment *, RefThing *) throw();
    static __forceinline void *operator new(unsigned n) throw()
    {
        void *p = GMemory::Alloc(n);
        if (p)
        {
            ((unsigned *)p)[1] = 0x56471e89;
            ((unsigned *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
};
// Creates or updates a color object and assigns it to the result value.
// From src/ThirdParty_Scaleform/0x009BA730_FUN_009BA730.cpp
// FUNCTION: 0x009BA730
void FUN_009BA730(State *state)
{
    RefThing *ref = 0;
    if (state->unk1C >= 1)
        ref = state->unk18->FUN_00935650(
            (RefThingCtor *)((char *(__thiscall *)(State *, unsigned))FUN_00983430)(state, 0));
    Object *obj;
    if (state->unk8 && state->unk8->vtable->type(state->unk8) == 0x15)
    {
        Object *x = state->unk8 ? (Object *)((char *)state->unk8 - 0x10) : 0;
        if (x)
            x->unk8->addref(x);
        ((RefHolder *)x)->FUN_009B9E50(ref);
        obj = x;
    }
    else
    {
        GASColorObject *color = new GASColorObject((GASEnvironment *)state->unk18, ref);
        obj = (Object *)color;
    }
    state->unk4->FUN_00984200(obj);
    if (obj)
        obj->unk8->release(obj, 0);
}
