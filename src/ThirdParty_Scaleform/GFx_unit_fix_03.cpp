#include "gfx/GMemory.h"
#include <windows.h>
#include <math.h>
#define _interlockedbittestandset vc8_intrin_bittestandset
#define _interlockedbittestandreset vc8_intrin_bittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

struct GFxCharacterHandle
{
    int refs;
    int unk4;
    void *second;
    void *first;
    ~GFxCharacterHandle();
};
struct Counted
{
    int refCount;
};
int **__fastcall FUN_0090F280(int **);
struct RCPtr
{
    int *p;
    RCPtr()
    {
        FUN_0090F280(&p);
    }
    void Assign(const RCPtr &);
};
struct DispObject;
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(DispObject *, int);
};
struct DispObject
{
    int unk0;
    int unk4;
    Dispatch *unk8;
};
struct ObjState
{
    DispObject *unk0;
    DispObject *unk4;
    unsigned char unk8;
};
void __fastcall FUN_00980BF0(ObjState *);
struct RefObj
{
    void *unk0;
    void *unk4;
    RefObj *unk8;
    int unkC;
    unsigned unk10;
    unsigned unk14;
    void FUN_009802B0();
};

// From src/ThirdParty_Scaleform/0x0094F1F0_FUN_0094F1F0.cpp
struct Node;
struct NodeVT
{
    void(__thiscall *f0)(Node *);
    void(__fastcall *f1)(Node *, int);
};
struct Node
{
    int pad[2];
    NodeVT *vt;
};
struct Inner
{
    void Assign(const void *p);
};
void __stdcall FUN_00980E50_dummy();

struct Holder
{
    Node *node;
    Counted *cnt;
    char rest[4];
    Holder *Assign(const Holder &o);
};
void __stdcall FUN_00980E50(const void *p);
struct GASFunctionRefBase
{
    void Assign(const GASFunctionRefBase &orig);
};

// Assigns a (node, refcount, rest) triple, releasing the old one.
// FUNCTION: 0x0094F1F0
Holder *Holder::Assign(const Holder &o)
{
    if (o.node)
        o.node->vt->f0(o.node);
    if (node)
        node->vt->f1(node, 0);
    node = o.node;
    Counted *n = o.cnt;
    if (n)
        n->refCount++;
    Counted *old = cnt;
    if (old)
    {
        if (--old->refCount <= 0)
        {
            ((GFxCharacterHandle *)old)->~GFxCharacterHandle();
            GMemory::Free(old);
        }
    }
    cnt = o.cnt;
    ((GASFunctionRefBase *)rest)->Assign(*(const GASFunctionRefBase *)o.rest);
    return this;
}

// From src/ThirdParty_Scaleform/0x0094F360_FUN_0094F360.cpp
struct FUN_0094F360_t
{
    int unk0;
    int unk4;
    volatile int unk8;
    RCPtr unkC;
    int unk10;
    GFxCharacterHandle *volatile unk14;
    unsigned char unk18;
    char pad19[0x4b];
    unsigned char unk64;
    void FUN_0094F360(int, GFxCharacterHandle *, int, const RCPtr &, int, unsigned char);
};
// Updates the stored values and reference-counted pair.
// FUNCTION: 0x0094F360
void FUN_0094F360_t::FUN_0094F360(int a, GFxCharacterHandle *b, int c, const RCPtr &d, int e, unsigned char f)
{
    unk4 = a;
    if (b)
        ++b->refs;
    GFxCharacterHandle *old = unk14;
    if (old && --old->refs <= 0)
    {
        old->~GFxCharacterHandle();
        GMemory::Free(old);
    }
    unk14 = b;
    unk8 = e;
    unk10 = c;
    unk0 = 0;
    unkC.Assign(d);
    unk18 = f;
    unk64 = 0;
}

// From src/ThirdParty_Scaleform/0x0094F3D0_FUN_0094F3D0.cpp
int **__fastcall FUN_0090F280(int **);
struct RCPtr_94F3D0
{
    int *p;
    void Assign(const RCPtr_94F3D0 &);
};
struct FUN_0094F3D0_t
{
    int unk0;
    volatile int unk4;
    volatile int unk8;
    RCPtr_94F3D0 unkC;
    int unk10;
    GFxCharacterHandle *volatile unk14;
    char unk18;
    char pad19[3];
    char unk1C;
    char pad1D[15];
    char unk2C;
    char pad2D[15];
    char unk3C;
    char pad3D[15];
    int unk4C;
    char unk50;
    char pad51[15];
    int unk60;
    char unk64;
    FUN_0094F3D0_t(RCPtr_94F3D0 *, int, bool, char);
};
// Initializes the object and assigns its reference-counted pointer.
// FUNCTION: 0x0094F3D0
FUN_0094F3D0_t::FUN_0094F3D0_t(RCPtr_94F3D0 *volatile a, int b, bool c, char d)
{
    FUN_0090F280(&unkC.p);
    unk14 = 0;
    unk1C = 0;
    unk2C = 0;
    unk3C = 0;
    unk4C = 0;
    unk50 = 0;
    unk60 = 0;
    unk4 = c ? 4 : !(a->p + 3);
    GFxCharacterHandle *p = unk14;
    if (p && --p->refs <= 0)
    {
        p->~GFxCharacterHandle();
        GMemory::Free(p);
    }
    unk14 = 0;
    unk8 = b;
    unk10 = -1;
    unk0 = 0;
    unkC.Assign(*a);
    unk18 = d;
    unk64 = 0;
}

// From src/ThirdParty_Scaleform/0x0094F470_FUN_0094F470.cpp
int **__fastcall FUN_0090F280(int **);
struct FUN_0094F470_t
{
    int unk0;
    volatile int unk4;
    volatile int unk8;
    RCPtr unkC;
    int unk10;
    GFxCharacterHandle *volatile unk14;
    char unk18;
    char pad19[3];
    char unk1C;
    char pad1D[15];
    char unk2C;
    char pad2D[15];
    char unk3C;
    char pad3D[15];
    int unk4C;
    char unk50;
    char pad51[15];
    int unk60;
    char unk64;
    FUN_0094F470_t(int, const RCPtr &, int, bool, char);
};
// Initializes fields and assigns a reference-counted pointer.
// FUNCTION: 0x0094F470
FUN_0094F470_t::FUN_0094F470_t(int a, const RCPtr &b, int c, bool d, char e)
{
    unk14 = 0;
    unk1C = 0;
    unk2C = 0;
    unk3C = 0;
    unk4C = 0;
    unk50 = 0;
    unk60 = 0;
    unk4 = (d ? 4 : !(b.p + 3)) | 2;
    GFxCharacterHandle *p = unk14;
    if (p && --p->refs <= 0)
    {
        p->~GFxCharacterHandle();
        GMemory::Free(p);
    }
    unk14 = 0;
    unk8 = c;
    unk10 = a;
    unk0 = 0;
    unkC.Assign(b);
    unk64 = 0;
    unk18 = e;
}

// From src/ThirdParty_Scaleform/0x0094F6F0_FUN_0094F6F0.cpp
struct Value
{
    unsigned char type;
    char pad[15];
    void FUN_00983360();
};
struct Callback
{
    char pad[8];
    void(__fastcall **vtable)(Callback *, int);
};
struct PairValue
{
    Value value;
    Callback *cb;
    __forceinline void cleanup()
    {
        Callback *q = cb;
        if (q)
            q->vtable[1](q, 0);
        if (value.type >= 5)
            value.FUN_00983360();
    }
};
struct Ref_94F6F0
{
    char pad[8];
    LONG refs;
};
struct FUN_0094F6F0_t
{
    char pad[12];
    Ref_94F6F0 *ref;
    char pad10[4];
    GFxCharacterHandle *pair;
    char pad18[4];
    Value a;
    Value b;
    PairValue c;
    PairValue d;
    void FUN_0094F6F0();
};
// Releases four values and their associated references.
// FUNCTION: 0x0094F6F0
void FUN_0094F6F0_t::FUN_0094F6F0()
{
    d.cleanup();
    c.cleanup();
    if (b.type >= 5)
        b.FUN_00983360();
    if (a.type >= 5)
        a.FUN_00983360();
    GFxCharacterHandle *p = pair;
    if (p && --p->refs <= 0)
    {
        p->~GFxCharacterHandle();
        GMemory::Free(p);
    }
    Ref_94F6F0 *r = ref;
    if (InterlockedExchangeAdd(&r->refs, -1) - 1 == 0)
        GMemory::Free(r);
}

// From src/ThirdParty_Scaleform/0x00950A90_FUN_00950A90.cpp
struct ScaleformTarget;
struct Ref;
struct RefVTable
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    char pad[8];
    RefVTable *table;
    char padC[4];
    char unk10[1];
};
struct ScaleformOwner
{
    Ref *Method(ScaleformTarget *);
};
struct GFxHolder
{
    char pad[8];
    int a, b;
    char pad10[12];
    int c;
};
struct TargetVTable
{
    void *slots[23];
    GFxHolder *(__thiscall *get)(void *);
};
struct Target
{
    TargetVTable *table;
};
struct GASValue
{
    unsigned char type;
    int data[3];
    GASValue(int *);
    void FUN_00983360();
};
bool FUN_00934040(GASValue *, GASValue *, void *, GFxHolder *, int, int, int);
struct Args
{
    Ref *ref;
    ScaleformOwner *owner;
    int value;
};
struct ScaleformTarget
{
    char pad[0x24];
    Target *target;
    bool FUN_00950A90(int, Args *, GASValue *, int);
};
// Invokes a function value with its associated object and holder.
// FUNCTION: 0x00950A90
bool ScaleformTarget::FUN_00950A90(int a, Args *args, GASValue *result, int b)
{
    if (target)
    {
        if (args->ref)
            args->ref->table->add(args->ref);
        Ref *ref = args->ref;
        Ref *owner = 0;
        if (args->owner)
        {
            Ref *temp = args->owner->Method(this);
            if (temp)
                temp->table->add(temp);
            owner = temp;
        }
        void *object = ref ? (void *)ref->unk10 : owner ? (void *)((char *)owner + 0x6c) : 0;
        GFxHolder *holder = target->table->get(target);
        GASValue value(&args->value);
        int count = ((holder->a - holder->b) >> 4) + holder->c * 32 - 32;
        bool r = FUN_00934040(&value, result, object, holder, b, count, a);
        if (value.type >= 5)
            value.FUN_00983360();
        if (owner)
            owner->table->release(owner, 0);
        if (ref)
            ref->table->release(ref, 0);
        return r;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x00950D30_FUN_00950D30.cpp
struct Input
{
    GFxCharacterHandle *FUN_0097DC20();
};
struct Object
{
    char pad[0xacc];
    GFxCharacterHandle *ptr;
    void FUN_00950D30(Input *);
};
// Replaces the retained object obtained from the input.
// FUNCTION: 0x00950D30
void Object::FUN_00950D30(Input *input)
{
    if (!input)
    {
        GFxCharacterHandle *old = ptr;
        if (old && --old->refs <= 0)
        {
            old->~GFxCharacterHandle();
            GMemory::Free(old);
        }
        ptr = 0;
        return;
    }
    GFxCharacterHandle *value = input->FUN_0097DC20();
    if (value)
        ++value->refs;
    GFxCharacterHandle *old = ptr;
    if (old && --old->refs <= 0)
    {
        old->~GFxCharacterHandle();
        GMemory::Free(old);
    }
    ptr = value;
}

// From src/ThirdParty_Scaleform/0x00951910_FUN_00951910.cpp
void __fastcall FUN_00980BF0(ObjState *state);

struct Owner
{
    int pad[3];
    int refCount;
    void FUN_009802B0();
};
struct Holder_951910
{
    Owner *owner;
    DispObject *obj;
    GFxCharacterHandle *pair;
    ObjState state;
};

// Releases the held pair, object and owner reference.
// FUNCTION: 0x00951910
void __fastcall FUN_00951910(Holder_951910 *h)
{
    FUN_00980BF0(&h->state);
    GFxCharacterHandle *p = h->pair;
    if (p)
    {
        if (--*(int *)p <= 0)
        {
            p->~GFxCharacterHandle();
            GMemory::Free(p);
        }
    }
    DispObject *o = h->obj;
    if (o)
        o->unk8->release(o, 0);
    Owner *ow = h->owner;
    if (--ow->refCount == 0)
        ow->FUN_009802B0();
}

// From src/ThirdParty_Scaleform/0x00955BD0_FUN_00955BD0.cpp
void __fastcall FUN_00980BF0(ObjState *state);

struct FreeListOwner_955BD0;
struct Entry_955BD0
{
    int key;
    RefObj *ref;
    DispObject *target;
    GFxCharacterHandle *pair;
    ObjState state;
};
struct Table_955BD0
{
    int unk0;
    int count;
    Entry_955BD0 entries[1];
};
struct FUN_00955BD0_t
{
    Table_955BD0 *table;
    void FUN_00955BD0();
};

// Clears the table and releases the objects held by its occupied entries.
// FUNCTION: 0x00955BD0
void FUN_00955BD0_t::FUN_00955BD0()
{
    if (table)
    {
        unsigned mask = table->count;
        for (unsigned i = 0; i <= mask; ++i)
        {
            Entry_955BD0 *e = &table->entries[i];
            if (e->key != -2)
            {
                FUN_00980BF0(&e->state);
                GFxCharacterHandle *pair = e->pair;
                if (pair && --pair->refs <= 0)
                {
                    pair->~GFxCharacterHandle();
                    GMemory::Free(pair);
                }
                if (e->target)
                    e->target->unk8->release(e->target, 0);
                RefObj *ref = e->ref;
                if (--ref->unkC == 0)
                    ref->FUN_009802B0();
                e->key = -2;
            }
        }
        GMemory::Free(table);
        table = 0;
    }
}

// From src/ThirdParty_Scaleform/0x00956050_FUN_00956050.cpp
struct Array
{
    void *data;
    void FUN_00924320(int);
};
struct State
{
    int pad[3];
    Counted *unkC;
    int unk10;
    Counted *unk14;
    int unk18;
    RefObj *unk1C;
    Array unk20;
    int pad24[5];
    GFxCharacterHandle *unk38;
    void FUN_00956050();
};
void __fastcall FUN_00980BF0(State *);
// Releases owned references and storage, then clears the state.
// FUNCTION: 0x00956050
void State::FUN_00956050()
{
    GFxCharacterHandle *p = unk38;
    if (p && --p->refs <= 0)
    {
        p->~GFxCharacterHandle();
        GMemory::Free(p);
    }
    unk20.FUN_00924320(0);
    if (unk20.data)
        GMemory::Free(unk20.data);
    RefObj *ref = unk1C;
    if (--ref->unkC == 0)
        ref->FUN_009802B0();
    Counted *q = unk14;
    if (q && --q->refCount == 0)
        GMemory::Free(q);
    q = unkC;
    if (q && --q->refCount == 0)
        GMemory::Free(q);
    FUN_00980BF0(this);
}

// From src/ThirdParty_Scaleform/0x009563F0_FUN_009563F0.cpp
void __fastcall FUN_00980BF0(ObjState *);
struct Source
{
    RefObj *ref;
    DispObject *target;
    GFxCharacterHandle *pair;
    ObjState state;
};
struct Entry_9563F0
{
    int key;
    Source source;
};
struct Table_9563F0
{
    unsigned count, mask;
    Entry_9563F0 entries[1];
};
struct Hash
{
    Table_9563F0 *table;
    void FUN_00955BD0();
    void FUN_00957D40(Source *, unsigned);
    void FUN_009563F0(unsigned);
};
// Resizes the hash table and transfers its occupied entries.
// FUNCTION: 0x009563F0
void Hash::FUN_009563F0(unsigned n)
{
    unsigned i = 0;
    if (n <= i)
    {
        FUN_00955BD0();
        return;
    }
    unsigned size;
    if (n < 8)
        size = 8;
    else
    {
        float f = (float)log((float)(n - 1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        size = 1 << (unsigned)f;
    }
    Hash tmp;
    tmp.table = 0;
    tmp.table = (Table_9563F0 *)GMemory::Alloc(size * 28 + 8);
    tmp.table->count = 0;
    tmp.table->mask = size - 1;
    for (unsigned i = 0; i < size; ++i)
        tmp.table->entries[i].key = -2;
    if (table)
    {
        unsigned count = table->mask + 1;

        do
        {
            Entry_9563F0 *e = &table->entries[i];
            if (e->key != -2)
            {
                Source *src = &e->source;
                tmp.FUN_00957D40(src, src->ref->unk10);
                FUN_00980BF0(&src->state);
                GFxCharacterHandle *pair = src->pair;
                if (pair && --pair->refs <= 0)
                {
                    pair->~GFxCharacterHandle();
                    GMemory::Free(pair);
                }
                DispObject *target = src->target;
                if (target)
                    target->unk8->release(target, 0);
                RefObj *ref = src->ref;
                if (--ref->unkC == 0)
                    ref->FUN_009802B0();
                e->key = -2;
            }
            ++i;
        } while (--count);
        GMemory::Free(table);
    }
    table = tmp.table;
    tmp.table = 0;
    tmp.FUN_00955BD0();
}

// From src/ThirdParty_Scaleform/0x00956780_FUN_00956780.cpp
struct Entry_956780;
struct Ops
{
    void *unk0;
    void(__fastcall *release)(Entry_956780 *, int);
};
struct Entry_956780
{
    void *unk0;
    void *unk4;
    Ops *ops;
};
struct State_956780
{
    int pad[4];
};
void __fastcall FUN_00980BF0(State_956780 *);
struct FUN_00924320_t
{
    void FUN_00924320(int);
};
struct FUN_00927540_t
{
    FUN_00927540_t *next;
    int unk4;
    GFxCharacterHandle *unk8;
    Entry_956780 *unkC;
    int pad10[4];
    State_956780 state;
    FUN_00924320_t data;
};
void __fastcall FUN_00927540(FUN_00927540_t *);
struct FUN_00956780_t
{
    char pad0[0x58];
    FUN_00927540_t *head;
    int unk5C;
    unsigned count;
    void FUN_00956780(FUN_00927540_t *);
};
// Releases an entry's resources and returns it to the cache or frees it.
// FUNCTION: 0x00956780
void FUN_00956780_t::FUN_00956780(FUN_00927540_t *p)
{
    p->unk4 = 0;
    _ReadWriteBarrier();
    if (p->unkC)
        p->unkC->ops->release(p->unkC, 0);
    p->unkC = 0;
    _ReadWriteBarrier();
    GFxCharacterHandle *ref = p->unk8;
    if (ref && --ref->refs <= 0)
    {
        ref->~GFxCharacterHandle();
        GMemory::Free(ref);
    }
    p->unk8 = 0;
    FUN_00980BF0(&p->state);
    p->data.FUN_00924320(0);
    if (count < 50)
    {
        p->next = head;
        ++count;
        head = p;
    }
    else
    {
        FUN_00927540(p);
        GMemory::Free(p);
    }
}
