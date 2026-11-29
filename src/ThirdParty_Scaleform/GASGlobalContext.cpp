#include "GASGlobalContext.h"

struct Object;

struct Log
{
    char pad0[0x78];
    int unk78;
};

struct Ref
{
    char pad0[0x0c];
    int refs;
};

struct State
{
    Object *unk0;
    Object *unk4;
    unsigned char unk8;
};

void __fastcall FUN_00980BF0(State *);

struct Value
{
    unsigned char tag;
    int data[3];

    State *FUN_00983020(State *, Log *);
    Object *FUN_00983120(Log *);
    void FUN_00983360();
};

struct X
{
    Ref *ref;
    Ref **FUN_00980830(Ref **, const char *);
};

struct Entry
{
    int next;
    X key;
    Value value;
};

struct Table
{
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct Hash
{
    Table *table;

    __forceinline Entry *GetEntry(unsigned index) const
    {
        return (Entry *)((char *)table + index * sizeof(Entry));
    }
};

struct Iterator
{
    Hash *hash;
    unsigned index;

    __forceinline Iterator(Hash *owner, unsigned position) : hash(owner), index(position)
    {
    }

    __forceinline Entry *GetEntry() const
    {
        return hash->GetEntry(index);
    }

    __forceinline bool IsEnd() const
    {
        if (hash && hash->table && index <= hash->table->mask)
            return false;
        return true;
    }

    void FUN_00933AC0();
};

__forceinline Iterator Begin(Hash *hash)
{
    Table *table = hash->table;
    if (!table)
    {
        Iterator end(reinterpret_cast<Hash *>(table), 0);
        return end;
    }

    unsigned mask = table->mask;
    unsigned index = 0;
    Entry *entry = table->entries;
    do
    {
        if (entry->next != -2)
            break;
        ++index;
        ++entry;
    } while (index <= mask);
    return Iterator(hash, index);
}

struct Context
{
    char pad0[0x18];
    Hash hash;
};

struct VirtualObject
{
    virtual void vf0();
    virtual void vf4();
    virtual int GetType();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual bool GetMember(int *, int *, Value *);
};

struct Object
{
    char pad0[0x10];
    VirtualObject base;
};

struct Owner
{
    char pad0[0xa4];
    Ref *fallback;
    char padA8[0x74];
    int unk11C;
    char pad120[0x170];
    Context *context;

    Ref **FindClassName(Ref **, Log *, VirtualObject *);
};

// Finds the key for an object, appending ".prototype" when its prototype
// matches.

struct Rel
{
    virtual void f0();
    virtual void f1();
};

struct Rel2
{
    int a;
    Rel *r;
};

// From src/ThirdParty_Scaleform/0x00939530_FUN_00939530.cpp

// FUNCTION: 0x00939530
GASGlobalContext::~GASGlobalContext() throw()
{
    m298.FUN_009536D0();
    if (o290)
        o290->vt->f(o290, 0);
    m278.FUN_00924890();
    m274.FUN_009357B0();
    m270.FUN_009151B0();
    m10.FUN_009B5D50();
}

// From src/ThirdParty_Scaleform/0x00935D10_FUN_00935D10.cpp
// FUNCTION: 0x00935D10
Ref **Owner::FindClassName(Ref **out, Log *log, VirtualObject *input)
{
    unsigned flags = 0;
    if (input)
    {
        Object *object;
        int type = input->GetType();
        switch (type)
        {
        case 2:
        case 3:
        case 4:
        case 5: {
            VirtualObject *base = (VirtualObject *)((char *)input - 0x6c);
            typedef void *(__thiscall * GetObject)(VirtualObject *);
            object = (Object *)((GetObject)(*(void ***)base)[0x36])(base);
            break;
        }
        default:
            object = (Object *)((char *)input - 0x10);
        }

        Iterator first = Begin(&context->hash);
        Iterator it(first.hash, first.index);
        while (!it.IsEnd())
        {
            X *key = (X *)((char *)it.GetEntry() + 0x0c);
            Value *value = (Value *)((char *)it.GetEntry() + 0x10);
            int objectType = object->base.GetType();
            if (objectType == 0x17)
            {
                State state;
                bool equal = (value->tag == 8 || value->tag == 11) &&
                             (flags |= 1, value->FUN_00983020(&state, log)->unk0 == object);
                if (flags & 1)
                {
                    flags &= ~1u;
                    FUN_00980BF0(&state);
                }
                if (equal)
                {
                    Ref *ref = key->ref;
                    *out = ref;
                    ++ref->refs;
                    return out;
                }
            }
            else
            {
                if (value->tag == 6 && value->FUN_00983120(log) == object)
                {
                    Ref *ref = key->ref;
                    *out = ref;
                    ++ref->refs;
                    return out;
                }

                if ((value->tag == 8 || value->tag == 11))
                {
                    State state;
                    value->FUN_00983020(&state, log);
                    Value result;
                    result.tag = 0;
                    VirtualObject *base = (VirtualObject *)((char *)state.unk0 + 0x10);
                    bool found = base->GetMember(&log->unk78, &unk11C, &result);
                    if (found && result.tag == 6 && result.FUN_00983120(log) == object)
                    {
                        key->FUN_00980830(out, ".prototype");
                        if (result.tag >= 5)
                            result.FUN_00983360();
                        FUN_00980BF0(&state);
                        return out;
                    }
                    if (result.tag >= 5)
                        result.FUN_00983360();
                    FUN_00980BF0(&state);
                }
            }
            it.FUN_00933AC0();
        }
    }
    Ref *ref = fallback;
    *out = ref;
    ++ref->refs;
    return out;
}
