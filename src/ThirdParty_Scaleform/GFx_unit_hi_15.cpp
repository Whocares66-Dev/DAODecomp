#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

struct Holder
{
    char pad[16];
    void *ptr;
    void Release();
};
class GFxTextParagraphFormat : public GRefCountBaseImpl
{
  public:
    void FUN_009A0320();
    ~GFxTextParagraphFormat() throw()
    {
        FUN_009A0320();
    }
};
class GFxTextFormat
{
  public:
    char pad[0x2c];
    GFxTextParagraphFormat paragraph;
    ~GFxTextFormat() throw();
};
struct Entry
{
    int key;
    int unk4;
    int unk8;
    int unkC;
    GFxTextFormat *value;
};
struct Table
{
    int unk0;
    unsigned mask;
    Entry entries[1];
};
void __fastcall FUN_009AA970(Table **);
struct TableOwner
{
    Table *table;
    void FUN_009ABA10();
};
struct Iterator
{
    TableOwner *owner;
    unsigned i;
    Iterator()
    {
    }
    Iterator(const Iterator &other) : owner(other.owner), i(other.i)
    {
    }
    __forceinline bool IsFinished() const
    {
        return !owner || !owner->table || i > owner->table->mask;
    }
    __forceinline GFxTextFormat *Get() const
    {
        return owner->table->entries[i].value;
    }
    __forceinline void Next()
    {
        unsigned mask = owner->table->mask;
        if (i <= mask && ++i <= mask)
        {
            do
            {
                if (owner->table->entries[i].key != -2)
                    break;
                ++i;
            } while (i <= mask);
        }
    }
};
__forceinline Iterator begin(TableOwner *p)
{
    Iterator it;
    if (!p->table)
    {
        it.owner = 0;
        it.i = 0;
    }
    else
    {
        it.i = 0;
        Table *t = p->table;
        Entry *e = t->entries;
        do
        {
            if (e->key != -2)
                break;
            ++it.i;
            ++e;
        } while (it.i <= t->mask);
        it.owner = p;
    }
    return it;
}
// Deletes the formats in the occupied table entries, then releases the table.
// From src/ThirdParty_Scaleform/0x009ABA10_FUN_009ABA10.cpp
// FUNCTION: 0x009ABA10
void TableOwner::FUN_009ABA10()
{
    Iterator it = begin(this);
    while (!it.IsFinished())
    {
        GFxTextFormat *value = it.Get();
        if (value)
        {
            value->paragraph.GFxTextParagraphFormat::~GFxTextParagraphFormat();
            value->GFxTextFormat::~GFxTextFormat();
            GMemory::Free(value);
        }
        it.Next();
    }
    FUN_009AA970(&table);
}

#include "gfx/GMemory.h"
#include <windows.h>
struct RefData
{
    unsigned size;
    int unk4;
    LONG refs;
    char data[1];
};
struct RefObj
{
    int unk0, unk4, unk8, refs;
    void FUN_009802B0();
    __forceinline void Release()
    {
        --refs;
        if (refs == 0)
            FUN_009802B0();
    }
};
class GASEnvironment;
class GASValue
{
  public:
    int *FUN_00983980(int *, GASEnvironment *, int) const;
};
class RCPtr
{
  public:
    void FUN_0090F880(RefData **);
    void FUN_0090F970(const char *);
};
int **__fastcall FUN_0090F280(int **);
void __fastcall FUN_0090FC30(RefData **);
class GString
{
  public:
    RefData *p;
    void FUN_0090F6E0(const char *);
};
void FUN_00930AD0(const char *, unsigned, RefData **);
class MemberVisitor
{
  public:
    int unk0;
    GASEnvironment *env;
    RCPtr *output;
    void FUN_009BC500(char ***, GASValue *, int);
};
// Converts a member name and value to escaped text and appends them.
// From src/ThirdParty_Scaleform/0x009BC500_FUN_009BC500.cpp
// FUNCTION: 0x009BC500
void MemberVisitor::FUN_009BC500(char ***name, GASValue *value, int unused)
{
    GString key;
    RefData *escaped;
    FUN_0090F280((int **)&key.p);
    FUN_0090F280((int **)&escaped);
    key.FUN_0090F6E0(**name);
    FUN_00930AD0(key.p->data, key.p->size & 0x7fffffff, &escaped);
    output->FUN_0090F880(&escaped);
    output->FUN_0090F970("=");
    FUN_0090FC30(&escaped);
    int *result = value->FUN_00983980((int *)&name, env, -1);
    key.FUN_0090F6E0(*(char **)*result);
    RefObj *temp = (RefObj *)name;
    temp->Release();
    FUN_00930AD0(key.p->data, key.p->size & 0x7fffffff, &escaped);
    output->FUN_0090F880(&escaped);
    output->FUN_0090F970("&");
    RefData *p = escaped;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
        GMemory::Free(p);
    p = key.p;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0)
        GMemory::Free(p);
}

struct Value
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    int rest1, rest2, rest3;
    void *FUN_00983120(void *);
    void FUN_00983360();
};
struct Object
{
    void FUN_009BDA30(void *);
};
struct Interface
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
    virtual char f13(void *, void *, Value *);
};
struct Context
{
    char pad[0x10];
    Interface iface;
};
struct Data
{
    char pad[0x58];
    char field[0x238];
    Context *context;
};
struct Container
{
    char pad[0x78];
    Data *data;
};
struct Argument
{
    char pad[0x18];
    Container *container;
};
// Resolves a value and applies the associated object to its container.
// From src/ThirdParty_Scaleform/0x009BDBA0_FUN_009BDBA0.cpp
// FUNCTION: 0x009BDBA0
void FUN_009BDBA0(Argument *arg)
{
    Value value;
    value.type = 0;
    Data **p = &arg->container->data;
    Data *data = *p;
    if (data->context->iface.f13(p, data->field, &value) && value.type != 11)
    {
        Object *obj = (Object *)value.FUN_00983120(arg->container);
        if (obj)
        {
            char *p = (char *)obj + 16;
            if (p)
                ((Object *)(p - 16))->FUN_009BDA30(arg->container);
        }
    }
    if (value.type >= 5)
        value.FUN_00983360();
}
