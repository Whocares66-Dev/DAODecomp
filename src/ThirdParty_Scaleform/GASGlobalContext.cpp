#include "GASGlobalContext.h"

struct GASGlobalContextObject;

struct Log
{
    char pad0[0x78];
    int unk78;
};

struct GASGlobalContextRef
{
    char pad0[0x0c];
    int refs;
};

struct GASGlobalContextState
{
    GASGlobalContextObject *unk0;
    GASGlobalContextObject *unk4;
    unsigned char unk8;
};

void __fastcall FUN_00980BF0(GASGlobalContextState *);

struct GASGlobalContextValue
{
    unsigned char tag;
    int data[3];

    GASGlobalContextState *FUN_00983020(GASGlobalContextState *, Log *);
    GASGlobalContextObject *FUN_00983120(Log *);
    void FUN_00983360();
};

struct X
{
    GASGlobalContextRef *ref;
    GASGlobalContextRef **FUN_00980830(GASGlobalContextRef **, const char *);
};

struct GASGlobalContextEntry
{
    int next;
    X key;
    GASGlobalContextValue value;
};

struct Table
{
    unsigned count;
    unsigned mask;
    GASGlobalContextEntry entries[1];
};

struct Hash
{
    Table *table;

    __forceinline GASGlobalContextEntry *GetEntry(unsigned index) const
    {
        return (GASGlobalContextEntry *)((char *)table + index * sizeof(GASGlobalContextEntry));
    }
};

struct Iterator
{
    Hash *hash;
    unsigned index;

    __forceinline Iterator(Hash *owner, unsigned position) : hash(owner), index(position)
    {
    }

    __forceinline GASGlobalContextEntry *GetEntry() const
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
    GASGlobalContextEntry *entry = table->entries;
    do
    {
        if (entry->next != -2)
            break;
        ++index;
        ++entry;
    } while (index <= mask);
    return Iterator(hash, index);
}

struct GASGlobalContextContext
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
    virtual bool GetMember(int *, int *, GASGlobalContextValue *);
};

struct GASGlobalContextObject
{
    char pad0[0x10];
    VirtualObject base;
};

struct GASGlobalContextOwner
{
    char pad0[0xa4];
    GASGlobalContextRef *fallback;
    char padA8[0x74];
    int unk11C;
    char pad120[0x170];
    GASGlobalContextContext *context;

    GASGlobalContextRef **FindClassName(GASGlobalContextRef **, Log *, VirtualObject *);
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
GASGlobalContextRef **GASGlobalContextOwner::FindClassName(GASGlobalContextRef **out, Log *log, VirtualObject *input)
{
    unsigned flags = 0;
    if (input)
    {
        GASGlobalContextObject *object;
        int type = input->GetType();
        switch (type)
        {
        case 2:
        case 3:
        case 4:
        case 5: {
            VirtualObject *base = (VirtualObject *)((char *)input - 0x6c);
            typedef void *(__thiscall * GetObject)(VirtualObject *);
            object = (GASGlobalContextObject *)((GetObject)(*(void ***)base)[0x36])(base);
            break;
        }
        default:
            object = (GASGlobalContextObject *)((char *)input - 0x10);
        }

        Iterator first = Begin(&context->hash);
        Iterator it(first.hash, first.index);
        while (!it.IsEnd())
        {
            X *key = (X *)((char *)it.GetEntry() + 0x0c);
            GASGlobalContextValue *value = (GASGlobalContextValue *)((char *)it.GetEntry() + 0x10);
            int objectType = object->base.GetType();
            if (objectType == 0x17)
            {
                GASGlobalContextState state;
                bool equal = (value->tag == 8 || value->tag == 11) &&
                             (flags |= 1, value->FUN_00983020(&state, log)->unk0 == object);
                if (flags & 1)
                {
                    flags &= ~1u;
                    FUN_00980BF0(&state);
                }
                if (equal)
                {
                    GASGlobalContextRef *ref = key->ref;
                    *out = ref;
                    ++ref->refs;
                    return out;
                }
            }
            else
            {
                if (value->tag == 6 && value->FUN_00983120(log) == object)
                {
                    GASGlobalContextRef *ref = key->ref;
                    *out = ref;
                    ++ref->refs;
                    return out;
                }

                if ((value->tag == 8 || value->tag == 11))
                {
                    GASGlobalContextState state;
                    value->FUN_00983020(&state, log);
                    GASGlobalContextValue result;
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
    GASGlobalContextRef *ref = fallback;
    *out = ref;
    ++ref->refs;
    return out;
}
