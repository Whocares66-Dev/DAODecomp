#include <windows.h>

namespace GMemory
{
void *__stdcall Alloc(unsigned int size) throw();
void __stdcall Free(void *ptr) throw();
} // namespace GMemory

struct Data
{
    unsigned length;
    unsigned capacity;
    volatile long refs;
    char text[1];
};

int **__fastcall FUN_0090F280(int **p) throw();

struct RCPtr
{
    Data *data;
    RCPtr() throw()
    {
        FUN_0090F280((int **)&data);
    }
    RCPtr(const char *s) throw()
    {
        FUN_0090F2A0(s);
    }
    RCPtr *FUN_0090F2A0(const char *s) throw();
    ~RCPtr() throw()
    {
        Data *d = data;
        if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0)
        {
            GMemory::Free(d);
        }
    }
};

struct FUN_0097B320_t;

struct SmartPtr
{
    FUN_0097B320_t *p;
    SmartPtr() : p(0)
    {
    }
};

struct Sub18
{
    char unk18;
    char pad19[3];
    bool flag;
    Sub18() : flag(false)
    {
    }
};

struct Sub16
{
    int pad[3];
    bool flag;
    Sub16() : flag(false)
    {
    }
};

struct Sub40
{
    int pad[3];
    int a;
    Sub40() : a(0)
    {
    }
};

struct Sub50
{
    bool b;
    char pad[15];
    Sub50() : b(false)
    {
    }
};

struct Sub60
{
    int a;
    char pad[4];
    Sub60() : a(0)
    {
    }
};

struct FUN_0094F470_t
{
    int unk0;
    int unk4;
    int unk8;
    RCPtr unkC;
    int unk10;
    SmartPtr unk14;
    Sub18 sub18;
    Sub16 sub20;
    Sub16 sub30;
    Sub40 sub40;
    Sub50 sub50;
    Sub60 sub60;

    void *operator new(unsigned int sz) throw()
    {
        return GMemory::Alloc(sz);
    }

    void FUN_0094F360(int a, FUN_0097B320_t *b, int c, const RCPtr &d, int e, unsigned char f) throw();
    FUN_0094F470_t(int a, const RCPtr &b, int c, bool d, char e) throw();

    __forceinline FUN_0094F470_t(int a, FUN_0097B320_t *b, int c, const RCPtr &d, int e, unsigned char f) throw()
    {
        FUN_0094F360(a, b, c, d, e, f);
    }
};

struct Outer
{
    char pad0[0x1a8];
    int unk1a8;
};

struct Inner
{
    Outer *FUN_0099ADB0() throw();
};

struct Param1
{
    char pad0[0x6c];
    Inner inner;
    FUN_0097B320_t *FUN_0097DC20() throw();
};

struct TargetVtbl
{
    void *fn0;
    void(__fastcall *fn4)(void *, int);
};

struct Target
{
    int pad0[2];
    TargetVtbl *vtbl;
};

struct Sub10
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual Target *vf0C(int);
};

struct ThisClass
{
    char pad0[0x10];
    Sub10 sub10;
    void FUN_00954080(FUN_0094F470_t *p);
    void FUN_0094D510(FUN_0094F470_t *p);
    void FUN_00954610(Param1 *param_1, const char *param_2, int param_3);
};

struct Ref;
struct RefOps
{
    void(__thiscall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    char pad[8];
    RefOps *ops;
};
struct Array
{
    Ref **data;
    unsigned size;
    void FUN_00951840(unsigned);
};
__forceinline Ref **append(Array *a)
{
    unsigned size = a->size + 1;
    a->FUN_00951840(size);
    return &a->data[size - 1];
}
struct UnnamedObject
{
    char pad[0xa80];
    Array array;
    void FUN_00955B00(Ref *);
};
// Adds a reference to the array if it is not already present.

struct FUN_009804B0Receiver
{
    int FUN_009804B0(const char *);
};
struct ScaleformObject
{
    void *FUN_00955B90(void *);
};
struct Node
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct Context
{
    char pad[0x23c];
    FUN_009804B0Receiver receiver;
};
struct Result
{
    char pad[0x78];
    Context *context;
};
struct Provider
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4c();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual Result *f5c();
};
struct FUN_009560D0Receiver
{
    char pad[0x24];
    Provider *provider;
    char pad28[0x9c4];
    ScaleformObject *object;
    void *FUN_009560D0(const char *);
};
// Looks up a string key in the associated Scaleform object.

struct RefObj
{
    int unk0[3];
    int unkC;
    unsigned unk10;
    void FUN_009802B0();
};
struct Holder
{
    int unk0[5];
    Holder *Assign(const Holder &);
};
struct Source
{
    RefObj *ref;
    Holder holder;
};
struct Object
{
    int next;
    RefObj *ref;
    Holder holder;
    Object *FUN_009537F0(const Object *);
    Object *FUN_00953840(Source *, int);
};
struct Table
{
    unsigned count, mask;
    Object entries[1];
};
struct Hash
{
    Table *table;
    void FUN_009563F0(unsigned);
    void FUN_00957D40(Source *, unsigned);
};
// Inserts an entry into the hash table, relocating an occupied bucket when
// needed.

// From src/ThirdParty_Scaleform/0x00954610_FUN_00954610.cpp
// FUNCTION: 0x00954610
void ThisClass::FUN_00954610(Param1 *param_1, const char *param_2, int param_3)
{
    if (param_1 == 0)
    {
        return;
    }
    Outer *outer = param_1->inner.FUN_0099ADB0();
    FUN_0094F470_t *p;
    int id = outer ? outer->unk1a8 : -1;
    if (id == -1)
    {
        p = new FUN_0094F470_t(4, param_1->FUN_0097DC20(), -1, RCPtr(param_2), param_3, 0);
    }
    else
    {
        p = new FUN_0094F470_t(id, RCPtr(param_2), param_3, true, 0);
    }
    if (p != 0)
    {
        Target *t = sub10.vf0C(0x16);
        if (t != 0)
        {
            t->vtbl->fn4(t, 0);
            FUN_00954080(p);
            return;
        }
        FUN_0094D510(p);
    }
}

// From src/ThirdParty_Scaleform/0x00955B00_FUN_00955B00.cpp
// FUNCTION: 0x00955B00
void UnnamedObject::FUN_00955B00(Ref *p)
{
    for (unsigned i = 0; i < array.size; ++i)
        if (array.data[i] == p)
            return;
    if (p)
        p->ops->add(p);
    Ref **slot = append(&array);
    if (p)
        p->ops->add(p);
    if (*slot)
        (*slot)->ops->release(*slot, 0);
    *slot = p;
    if (p)
        p->ops->release(p, 0);
}

// From src/ThirdParty_Scaleform/0x009560D0_FUN_009560D0.cpp
// FUNCTION: 0x009560D0
void *FUN_009560D0Receiver::FUN_009560D0(const char *text)
{
    if (object && provider)
    {
        Result *r = ((Provider *volatile &)provider)->f5c();
        Context *c = r->context;
        Node *node = (Node *)c->receiver.FUN_009804B0(text);
        ++node->refs;
        text = (const char *)node;
        void *result = object->FUN_00955B90(&text);
        if (--node->refs == 0)
            node->FUN_009802B0();
        return result;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00957D40_FUN_00957D40.cpp
// FUNCTION: 0x00957D40
void Hash::FUN_00957D40(Source *src, unsigned hash)
{
    unsigned &index = hash;
    if (!table)
        FUN_009563F0(8);
    else if (table->count * 5 > (table->mask + 1) * 4)
        FUN_009563F0((table->mask + 1) * 2);
    index &= table->mask;
    ++table->count;
    Table *t = table;
    Object *entry = &t->entries[index];
    if (entry->next == -2)
    {
        entry->FUN_00953840(src, -1);
        return;
    }
    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);
    Object *freeEntry = &t->entries[freeIndex];
    unsigned home = entry->ref->unk10 & t->mask;
    if (home == index)
    {
        if (freeEntry)
            freeEntry->FUN_009537F0(entry);
        RefObj *ref = src->ref;
        ++ref->unkC;
        RefObj *old = entry->ref;
        if (--old->unkC == 0)
            old->FUN_009802B0();
        entry->ref = ref;
        entry->holder.Assign(src->holder);
        entry->next = freeIndex;
    }
    else
    {
        Object *prev = &t->entries[home];
        while (prev->next != index)
            prev = &t->entries[prev->next];
        if (freeEntry)
            freeEntry->FUN_009537F0(entry);
        prev->next = freeIndex;
        RefObj *ref = src->ref;
        ++ref->unkC;
        RefObj *old = entry->ref;
        if (--old->unkC == 0)
            old->FUN_009802B0();
        entry->ref = ref;
        entry->holder.Assign(src->holder);
        entry->next = -1;
    }
}
