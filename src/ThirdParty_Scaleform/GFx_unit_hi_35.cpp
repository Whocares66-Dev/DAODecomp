#include "gfx/GFxSelection.h"

extern "C" void _ReadBarrier();
extern "C" void _WriteBarrier();
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadBarrier, _WriteBarrier, _ReadWriteBarrier)
#include <windows.h>
struct RCNode
{
    unsigned unk0;
    int unk4;
    volatile LONG refCount;
    unsigned char text[1];
};
struct RCPtr
{
    RCNode *p;
    void Assign(const RCPtr &);
    __forceinline RCPtr(const RCPtr &r) throw() : p(r.p)
    {
        InterlockedExchangeAdd(&p->refCount, 1);
    }
    __forceinline ~RCPtr() throw()
    {
        if (InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0)
            GMemory::Free(p);
    }
};
struct Pair
{
    int a, b;
};
struct Input
{
    RCPtr *key;
    Pair *value;
};
struct Payload
{
    RCPtr key;
    Pair value;
    __forceinline Payload(const Input &in) throw() : key(*in.key), value(*in.value)
    {
    }
    __forceinline void AssignInput(Input *);
};
__forceinline void Payload::AssignInput(Input *in)
{
    key.Assign(*in->key);
    value = *in->value;
}
struct FUN_009BB110_Context
{
    int unk0;
    RCPtr key;
    Pair value;
    __forceinline FUN_009BB110_Context(const Payload &v) throw() : unk0(-1), key(v.key), value(v.value)
    {
    }
    FUN_009BB110_Context *FUN_009BB110(const FUN_009BB110_Context *);
};
struct TableData
{
    unsigned count, mask;
    FUN_009BB110_Context entries[1];
};
struct Table
{
    TableData *data;
    void FUN_009BBA90(Input *, unsigned);
    void FUN_009BB290(unsigned);
};
void __fastcall FUN_009BB290(TableData **, void *, unsigned);
unsigned __stdcall FUN_0090F100(const unsigned char *, unsigned, unsigned);
struct HashInput
{
    const unsigned char *text;
    unsigned length;
};
__forceinline HashInput GetInput(RCNode *r)
{
    HashInput result;
    result.length = r->unk0 & 0x7fffffff;
    result.text = r->text;
    return result;
}
// Inserts an entry into a ref-counted hash table.
// From src/ThirdParty_Scaleform/0x009BBA90_FUN_009BBA90.cpp
// FUNCTION: 0x009BBA90
void Table::FUN_009BBA90(Input *input, unsigned hash)
{
    volatile unsigned initialized = 0;
    if (!data)
        FUN_009BB290(8);
    else if (data->count * 5 > data->mask * 4 + 4)
        FUN_009BB290(data->mask * 2 + 2);
    TableData *header = data;
    unsigned index = (volatile unsigned &)hash;
    index &= header->mask;
    _WriteBarrier();
    ++header->count;
    FUN_009BB110_Context *entry = &data->entries[index];
    if (entry->unk0 == -2)
    {
        Payload temp(*input);
        entry->FUN_009BB110_Context::FUN_009BB110_Context(temp);
    }
    else
    {
        hash = index;
        unsigned mask = data->mask;
        do
        {
            hash = (hash + 1) & mask;
        } while (data->entries[hash].unk0 != -2);
        FUN_009BB110_Context *vacant = &data->entries[hash];
        Payload *payload = (Payload *)&entry->key;
        RCPtr *key = &payload->key;
        RCNode *node = key->p;
        HashInput hi = GetInput(node);
        unsigned original = FUN_0090F100(hi.text, hi.length, 0x1505) & mask;
        if (original == index)
        {
            if (vacant)
                vacant->FUN_009BB110(entry);
            payload->AssignInput(input);
            entry->unk0 = hash;
        }
        else
        {
            unsigned otherMask = data->mask;
            node = key->p;
            hi = GetInput(node);
            original = FUN_0090F100(hi.text, hi.length, 0x1505) & otherMask;
            FUN_009BB110_Context *prev = &data->entries[original];
            while (prev->unk0 != index)
                prev = &data->entries[prev->unk0];
            if (vacant)
                vacant->FUN_009BB110(entry);
            prev->unk0 = hash;
            payload->AssignInput(input);
            entry->unk0 = -1;
        }
    }
}

struct Log;
struct Object;

struct Value
{
    unsigned char tag;
    int pad[3];
    int FUN_00983120(Log *);
    void FUN_00983360();
};

struct RefThingCtor
{
    unsigned char tag;
    int pad[3];
    RefThingCtor *FUN_00982C00(GFxASCharacter *);
};

struct Entry
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};

struct State
{
    Value *current;
    Value *start;
    Value *end;
    Value *previous;
    void *blocks;
    int count;
};

struct Context
{
    char pad[8];
    State stack;
    char pad20[0x58];
    Object *object;
};

struct Dispatch
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual bool f13(Object **, void *, Value *);
};

struct Holder
{
    char pad[0x10];
    Dispatch dispatch;
};

struct Object
{
    char pad[0x64];
    char member[0x1d8];
    unsigned *table;
    char pad240[0x50];
    Holder *holder;
};

void __fastcall FUN_00925520(State *);
void __fastcall FUN_00926290(State *);
Value *__fastcall FUN_00982A50(Value *, void *, const RefThingCtor *);
Entry *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
void FUN_009A44B0(Context *, void *, Entry **, int, int);

typedef Value *(__thiscall *CopyValue)(Value *, const RefThingCtor *);
typedef Entry *(__thiscall *Intern)(unsigned **, const char *, int, unsigned);

// Resolves the focus handler and invokes onSetFocus with the old and new focus.
// From src/ThirdParty_Scaleform/0x009BEE80_FUN_009BEE80.cpp
// FUNCTION: 0x009BEE80
void GASSelection::BroadcastOnSetFocus(GASEnvironment *env, GFxASCharacter *oldFocus, GFxASCharacter *newFocus)
{
    Context *ctx = reinterpret_cast<Context *>(env);
    Value value;
    value.tag = 0;
    if (ctx->object->holder->dispatch.f13(&ctx->object, ctx->object->member, &value))
    {
        int object = value.FUN_00983120((Log *)ctx);
        if (object && object + 0x10)
        {
            if (newFocus)
            {
                RefThingCtor temp;
                RefThingCtor *p = temp.FUN_00982C00(newFocus);
                State *first = &ctx->stack;
                ++first->current;
                if (first->current >= first->end)
                    FUN_00925520(first);
                if (first->current)
                    ((CopyValue)FUN_00982A50)(first->current, p);
                if (temp.tag >= 5)
                    ((Value *)&temp)->FUN_00983360();
            }
            else
            {
                ++ctx->stack.current;
                if (ctx->stack.current >= ctx->stack.end)
                    FUN_00925520(&ctx->stack);
                if (ctx->stack.current)
                    ctx->stack.current->tag = 1;
            }

            State *s = &ctx->stack;
            if (oldFocus)
            {
                RefThingCtor temp;
                RefThingCtor *p = temp.FUN_00982C00(oldFocus);
                ++s->current;
                if (s->current >= s->end)
                    FUN_00925520(s);
                if (s->current)
                    ((CopyValue)FUN_00982A50)(s->current, p);
                if (temp.tag >= 5)
                    ((Value *)&temp)->FUN_00983360();
            }
            else
            {
                ++s->current;
                if (s->current >= s->end)
                    FUN_00925520(s);
                if (s->current)
                    s->current->tag = 1;
            }

            int index = (s->current - s->start) + s->count * 32 - 32;
            Object *owner = ctx->object;
            Entry *entry = ((Intern)FUN_00980310)(&owner->table, "onSetFocus", 10, 0);
            ++entry->refs;
            FUN_009A44B0(ctx, (void *)(object + 0x10), &entry, 2, index);
            Entry *node = entry;
            if (--node->refs == 0)
                node->FUN_009802B0();

            int i = 2;
            do
            {
                if (s->current->tag >= 5)
                    s->current->FUN_00983360();
                --s->current;
                if (s->current < s->start)
                    FUN_00926290(s);
            } while (--i);
        }
    }
    if (value.tag >= 5)
        value.FUN_00983360();
}
