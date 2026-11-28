#include "gfx/GMemory.h"
#include <math.h>
#include <new>

class RefObj
{
  public:
    int unk0, unk4, unk8, unkC;
    void FUN_009802B0();
};
__forceinline void release(RefObj *p)
{
    --p->unkC;
    if (p->unkC == 0)
        p->FUN_009802B0();
}
class Result
{
  public:
    void FUN_009AF200(int);
    int unk0, unk4;
    struct Vtable
    {
        int unk0;
        void(__fastcall *finish)(Result *, int);
    } *unk8;
};
class Registry
{
  public:
    virtual void a();
    virtual void b();
    virtual void c();
    virtual Result *get(int);
};
class Owner
{
  public:
    char pad[16];
    Registry registry;
};
__forceinline Result *lookup(Registry *r)
{
    return r->get(0x1a);
}
class Provider
{
  public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual Owner *get();
};
struct Block
{
    char pad[0x74];
    Provider *provider;
};
struct State
{
    char pad[0x18];
    Block *block;
    int count;
};
char *__fastcall FUN_00983430(State *, void *, unsigned);
class Value
{
  public:
    void FUN_00983980(RefObj **, Block *, int);
};
void __stdcall FUN_009AF200(int);
// Looks up a registry entry and passes it the current value.
// From src/ThirdParty_Scaleform/0x009330D0_FUN_009330D0.cpp
// FUNCTION: 0x009330D0
void FUN_009330D0(State *state)
{
    if (state->count >= 1)
    {
        Result *result = lookup(&state->block->provider->get()->registry);
        if (result)
        {
            RefObj *obj;
            ((Value *)FUN_00983430(state, &obj, 0))->FUN_00983980(&obj, state->block, -1);
            result->FUN_009AF200(obj->unk0);
            release(obj);
            result->unk8->finish(result, 0);
        }
    }
}

struct Entry
{
    unsigned key;
    unsigned value;
    unsigned unk8;
    unsigned unkC;
};

struct Table
{
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct Holder
{
    Table *table;
    void FUN_00935A90(unsigned n);
    void FUN_00936910(unsigned *value, unsigned hash);
};

void __fastcall FUN_00933BA0(Holder *);

// Resizes a hash table and reinserts its occupied entries.
// From src/ThirdParty_Scaleform/0x00935A90_FUN_00935A90.cpp
// FUNCTION: 0x00935A90
void Holder::FUN_00935A90(unsigned n)
{
    if (n <= 0)
    {
        FUN_00933BA0(this);
        return;
    }

    unsigned size;
    if (n < 8)
    {
        size = 8;
    }
    else
    {
        n--;
        float f = (float)log((float)n);
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        size = 1 << (unsigned)f;
    }

    n = 0;
    Holder ref;
    ref.table = 0;
    ref.table = (Table *)GMemory::Alloc(size * 16 + 8);
    Table *&t = ref.table;
    t->count = 0;
    t->mask = size - 1;
    for (unsigned i = 0; i < size; ++i)
        t->entries[i].key = -2;

    if (table)
    {
        unsigned mask = table->mask;
        for (unsigned j = 0; j <= mask; ++j)
        {
            Entry *e = &table->entries[j];
            if (e->key != 0xfffffffe)
            {
                ref.FUN_00936910(&e->value, e->value);
                e->key = -2;
            }
        }
        GMemory::Free(table);
    }
    table = t;
}

struct Data
{
    struct Item
    {
        struct RefOps
        {
            void *unk0;
            void(__fastcall *Release)(Item *, int);
        };

        int pad0[2];
        RefOps *unk8;
    };

    struct Element
    {
        Item *ptr;

        Element() : ptr(0)
        {
        }

        ~Element()
        {
            if (ptr)
                ptr->unk8->Release(ptr, 0);
        }
    };

    Element *elements;
    unsigned int size;
    unsigned int packedCapacity;

    __forceinline void ReserveZero(unsigned int requested)
    {
        unsigned int flags = packedCapacity >> 30;
        if (flags)
        {
            if ((unsigned char)(flags >> 1) & 1)
            {
                if (requested < (packedCapacity & 0x3fffffff))
                    return;
            }
            if (flags & 1)
                return;
        }

        static_cast<volatile unsigned int &>(packedCapacity) = packedCapacity & 0xc0000000;
        Element *data = static_cast<Element *volatile &>(elements);
        if (data)
            GMemory::Free(data);
        elements = 0;
    }

    void FUN_00985E80(unsigned int capacity);
    void FUN_00951840(unsigned int newSize);
};

// Resizes the pointer array, releasing removed entries and clearing added
// entries.
// From src/ThirdParty_Scaleform/0x00951840_FUN_00951840.cpp
// FUNCTION: 0x00951840
void Data::FUN_00951840(unsigned int newSize)
{
    unsigned int oldSize = size;
    size = newSize;
    for (unsigned int i = newSize; i < oldSize; ++i)
    {
        elements[i].~Element();
    }

    unsigned int value = packedCapacity;
    unsigned int capacity = value & 0x3fffffff;
    if (!newSize)
    {
        ReserveZero(newSize);
    }
    else if (size > capacity || size <= (capacity >> 1))
    {
        FUN_00985E80((size >> 2) + size);
    }

    for (unsigned int i = oldSize; i < newSize; ++i)
    {
        new (elements + i) Element;
    }
}

struct Ref
{
    int pad[3];
    int count;
};
struct Item;

struct Item
{
    int pad[2];
    void(__thiscall **table)(Item *);
};
struct Tail
{
    void FUN_00980E00(const Tail *, int);
};
struct Object
{
    int unk0;
    Ref *unk4;
    Item *unk8;
    int *unkC;
    Tail unk10;
    Object *FUN_009537F0(const Object *other);
};
// Copies the fields and increments their associated references.
// From src/ThirdParty_Scaleform/0x009537F0_FUN_009537F0.cpp
// FUNCTION: 0x009537F0
Object *Object::FUN_009537F0(const Object *other)
{
    unk0 = other->unk0;
    unk4 = other->unk4;
    ++unk4->count;
    Item *item = other->unk8;
    if (item)
        item->table[0](item);
    unk8 = other->unk8;
    int *count = other->unkC;
    if (count)
        ++*count;
    unkC = other->unkC;
    unk10.FUN_00980E00(&other->unk10, 0);
    return this;
}
