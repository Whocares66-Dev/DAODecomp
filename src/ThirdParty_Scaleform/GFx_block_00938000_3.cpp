#include "GASFnCall.h" // verified class header (tools/adopt.py)

struct Context;
struct Value;
struct State;
void __fastcall FUN_00980BF0(State *) throw();
struct ScaleformObject
{
    int a, b, c;
    ~ScaleformObject() throw();
    ScaleformObject *FUN_00982CD0(ScaleformObject *) throw();
};
inline ScaleformObject::~ScaleformObject() throw()
{
    FUN_00980BF0((State *)this);
}
struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual bool f5(void *, Value *, Value *);
};

struct State;
void __fastcall FUN_00980BA0(State *, void *, void *, unsigned char) throw();
void __fastcall FUN_00980BF0(State *) throw();
struct Value
{
    unsigned char tag;
    unsigned char pad[15];
    void FUN_00983360();
    bool FUN_00983070(Context *, Interface *, Value *);
    ScaleformObject *FUN_00982CD0(ScaleformObject *) throw();
    Value *FUN_00982A50(const Value *);
};

inline GASFnCall::GASFnCall(int r, int o, int c, int n, int i) : unk04(r), unk08(o)
{
    unk0C.FUN_00980BA0(0, 0);
    unk18 = c;
    unk1C = n;
    unk20 = i;
}
inline GASFnCall::~GASFnCall()
{
    FUN_00980BF0(&unk0C);
}
struct Wrapper
{
    void FUN_00980CD0(const GASFnCall &, int) throw();
};
struct Stack
{
    Value *current;
    Value *base;
    Value *end;
    int unkC, unk10, blocks;
    void FUN_00925520();
    void FUN_00926290();
};
struct Context
{
    int pad[2];
    Stack stack;
    bool FUN_00938450(Interface *, Value *, Value *) throw();
};
void *__fastcall FUN_0099AD70(Interface *);

typedef void(__thiscall *RefAdd)(void *);
typedef void(__fastcall *RefRelease)(void *, int);
struct RefOps
{
    RefAdd add;
    RefRelease release;
};
struct Ref
{
    char pad[8];
    RefOps *ops;
    char padC[0x60];
    Interface iface;
};
struct RefPtr
{
    Ref *p;
    ~RefPtr() throw()
    {
        if (p)
            p->ops->release(p, 0);
    }
};
// Retrieves a member and invokes a function-valued result.

struct Pair
{
    unsigned *key;
    unsigned *value;
};
struct Table
{
    unsigned unk0;
    unsigned mask;
};
struct HashContainer
{
    Table *table;
    int FUN_00936560(Pair *, unsigned);
    void FUN_00937030(Pair *, unsigned);
    void FUN_009387C0(Pair *);
};
// Hashes a four-byte key and updates or inserts its associated value.

struct HNode
{
    int pad[4];
    unsigned hash;
};
struct HTable
{
    int unk0;
    unsigned mask;
};
struct HashSet;
struct FindResult
{
    HashSet *table;
    int index;
};
struct HashSet
{
    HTable *table;
    unsigned FindIndex(HNode *const *key, unsigned index);
    FindResult *FUN_00938700(FindResult *out, HNode **key);
    FindResult FUN_00938E40(HNode **key, bool flag);
};
// Finds a key directly or through the alternate lookup path.

struct Inner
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
    virtual int v12(int);
};
struct HolderBase
{
    virtual void b0();
    int a, b, c;
};
struct Holder : HolderBase, Inner
{
};
struct GASSuperObject
{
    char pad[0x20];
    Holder *held;
    int vfunction13(int);
};

// From src/ThirdParty_Scaleform/0x00938450_FUN_00938450.cpp
// FUNCTION: 0x00938450
bool Context::FUN_00938450(Interface *object, Value *name, Value *result) throw()
{
    bool ok = object->f5(this, name, result);
    if (ok && result->tag == 9)
    {
        Ref *ref = (Ref *)FUN_0099AD70(object);
        if (ref)
        {
            ref->ops->add(ref);
        }
        result->FUN_00983070(this, ref ? &ref->iface : object, result);
        if (ref)
            ref->ops->release(ref, 0);
    }
    else if (result->tag == 12)
    {
        ScaleformObject temp;
        result->FUN_00982CD0(&temp);
        Stack *s = &stack;
        ++s->current;
        if (s->current >= s->end)
            s->FUN_00925520();
        if (s->current)
            s->current->FUN_00982A50(name);
        RefPtr holder;
        holder.p = (Ref *)FUN_0099AD70(object);
        Ref *ref = holder.p;
        if (ref)
            ref->ops->add(ref);
        result->FUN_00983360();
        result->tag = 0;
        Interface *target = ref ? &ref->iface : object;
        int index = (s->current - s->base) + s->blocks * 32 - 32;
        ((Wrapper *)&temp)->FUN_00980CD0(GASFnCall((int)result, (int)target, (int)this, 1, index), 0);
        if (s->current->tag >= 5)
            s->current->FUN_00983360();
        --s->current;
        if (s->current < s->base)
            s->FUN_00926290();
        ok = true;
    }
    return ok;
}

// From src/ThirdParty_Scaleform/0x009387C0_FUN_009387C0.cpp
// FUNCTION: 0x009387C0
void HashContainer::FUN_009387C0(Pair *pair)
{
    unsigned i = 4;
    unsigned *key = pair->key;
    unsigned hash = 0x1505;
    do
    {
        hash = hash * 0x1003f + ((unsigned char *)key)[--i];
    } while (i > 0);
    Table *t = table;
    if (t)
    {
        int index = FUN_00936560(pair, t->mask & hash);
        if (index >= 0)
        {
            unsigned *entry = (unsigned *)t + index * 3 + 3;
            entry[0] = *key;
            entry[1] = *pair->value;
            return;
        }
    }
    FUN_00937030(pair, hash);
}

// From src/ThirdParty_Scaleform/0x00938E40_FUN_00938E40.cpp
// FUNCTION: 0x00938E40
FindResult HashSet::FUN_00938E40(HNode **key, bool flag)
{
    FindResult local;
    FindResult *p;
    if (flag)
    {
        if (table != 0)
        {
            int idx = FindIndex(key, (*key)->hash & table->mask);
            if (idx >= 0)
            {
                local.table = this;
                local.index = idx;
                p = &local;
                goto done;
            }
        }
        local.table = 0;
        local.index = 0;
        p = &local;
    }
    else
    {
        p = FUN_00938700(&local, key);
    }
done:
    return *p;
}
