#include <string.h>

struct GFxSpriteData
{
    void FUN_00966320(int, int, int, int);
};
struct GFxSprite
{
    void vfunction7(int, int, int *);
};

namespace GMemory
{
void __stdcall Free(void *);
}
struct Ref
{
    int count;
    char flag;
};
struct Item;
struct Ops
{
    void(__thiscall *acquire)(Item *);
    void(__fastcall *release)(Item *, int);
};
struct Object;
struct ObjectOps
{
    void *pad[20];
    bool(__thiscall *check)(Object *, void *, void *, int);
};
struct Object
{
    ObjectOps *ops;
};
struct Item
{
    int pad[2];
    Ops *ops;
    int unkC;
    Object object;
};
struct Entry
{
    Ref *ref;
    Item *item;
};
struct Array
{
    Entry *entries;
    unsigned size;
};
class GASTextFieldObject;
class GASEnvironment;
template <class T, class E> class GASPrototype
{
  public:
    char pad[0x54];
    Array *entries;
    bool FUN_0096D2F0(void *, GASPrototype *);
};
// Searches the prototype entries for a matching object.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct RefThing;
struct RefVtable
{
    void(__thiscall *AddRef)(RefThing *);
    void(__fastcall *Release)(RefThing *, int);
};
struct RefThing
{
    int unk0, unk4;
    RefVtable *unk8;
    int *FUN_00419080();
};
struct Value
{
    unsigned char type;
    int pad1, pad2, pad3;
    RefThing *FUN_00983120(void *);
    void FUN_00983360();
};
struct ArrayEntry
{
    int *ref;
    RefThing *object;
};
struct ArrayData
{
    ArrayEntry *entries;
    int unk4, unk8;
    void FUN_00924580(unsigned);
};
struct ContextVtable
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
    virtual bool get(void *, void *, Value *);
};
struct Context
{
    char pad[0x10];
    ContextVtable vtable;
};
struct GASObject
{
    char pad[0x44];
    ArrayData *array;
    void FUN_0096D3C0(int *, unsigned, Context *);
};
// Initializes an array or updates an entry from a context value.

namespace GMemory
{
void *__stdcall Alloc(unsigned);
void *__stdcall Realloc(void *, unsigned);
void __stdcall Free(void *);
} // namespace GMemory
typedef struct
{
    void *unk0;
    unsigned unk4;
    unsigned unk8;
    void FUN_0096EE80(unsigned);
} FUN_0096EE80_Context;
// Resizes the allocation according to its capacity flags.

// From src/ThirdParty_Scaleform/0x0096D2F0_FUN_0096D2F0.cpp
// FUNCTION: 0x0096D2F0
template <> bool GASPrototype<GASTextFieldObject, GASEnvironment>::FUN_0096D2F0(void *a, GASPrototype *b)
{
    if (this == b)
        return true;
    if (entries)
    {
        unsigned count = entries->size;
        for (unsigned i = 0; i < count; ++i)
        {
            Entry *e = &entries->entries[i];
            if (e->item && !e->ref->flag)
            {
                Ref *ref = e->ref;
                if (ref && --ref->count == 0)
                    GMemory::Free(ref);
                e->ref = 0;
                e->item = 0;
            }
            Item *p = e->item;
            if (p)
            {
                p->ops->acquire(p);
                p->ops->acquire(p);
                p->ops->release(p, 0);
                if (p->object.ops->check(&p->object, a, b, 1))
                {
                    p->ops->release(p, 0);
                    return true;
                }
                p->ops->release(p, 0);
            }
        }
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0096D3C0_FUN_0096D3C0.cpp
// FUNCTION: 0x0096D3C0
void GASObject::FUN_0096D3C0(int *arg, unsigned index, Context *ctx)
{
    if (!array && !ctx)
    {
        ArrayData *p = (ArrayData *)GMemory::Alloc(12);
        if (p)
        {
            p->entries = 0;
            p->unk4 = 0;
            p->unk8 = 0;
            p->FUN_00924580(index);
        }
        else
            p = 0;
        array = p;
        return;
    }
    Value v;
    v.type = 0;
    int *a = arg;
    int field = *a + 0x11c;
    if (ctx->vtable.get(a, (void *)field, &v))
    {
        RefThing *obj = v.FUN_00983120(0);
        if (obj)
            obj->unk8->AddRef(obj);
        ArrayEntry *entry = &array->entries[index];
        entry->object = obj;
        if (obj)
        {
            int *ref = obj->FUN_00419080();
            int *old = entry->ref;
            if (old && --*old == 0)
                GMemory::Free(old);
            entry->ref = ref;
        }
        else
        {
            int *old = entry->ref;
            if (old && --*old == 0)
                GMemory::Free(old);
            entry->ref = 0;
        }
        if (obj)
            obj->unk8->Release(obj, 0);
    }
    if (v.type >= 5)
        v.FUN_00983360();
}
