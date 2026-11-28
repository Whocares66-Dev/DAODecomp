struct Entry
{
    unsigned next, hash, value;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
struct HashTable
{
    Table *table;
    void FUN_0099EB90(unsigned);
    void FUN_0099EE40(unsigned *value, unsigned hash);
};
// Inserts a value into the hash table, relocating a displaced entry when
// needed.
// From src/ThirdParty_Scaleform/0x0099EE40_FUN_0099EE40.cpp
// FUNCTION: 0x0099EE40
void HashTable::FUN_0099EE40(unsigned *value, unsigned hash)
{
    if (!table)
        FUN_0099EB90(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_0099EB90(table->mask * 2 + 2);
    hash &= table->mask;
    ++table->count;
    Table *t = table;
    Entry *e = &t->entries[hash];
    unsigned next = e->next;
    if (next == (unsigned)-2)
    {
        e->next = -1;
        e->value = *value;
        e->hash = hash;
        return;
    }
    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != (unsigned)-2);
    Entry *freeEntry = &t->entries[freeIndex];
    if (e->hash == hash)
    {
        if (freeEntry)
        {
            freeEntry->next = next;
            freeEntry->hash = e->hash;
            freeEntry->value = e->value;
        }
        e->value = *value;
        e->next = freeIndex;
        e->hash = hash;
    }
    else
    {
        Entry *prev = &t->entries[e->hash];
        while (prev->next != hash)
            prev = &t->entries[prev->next];
        if (freeEntry)
        {
            freeEntry->next = next;
            freeEntry->hash = e->hash;
            freeEntry->value = e->value;
        }
        prev->next = freeIndex;
        e->value = *value;
        e->next = -1;
        e->hash = hash;
    }
}

struct Obj;
struct Ops
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int pad[2];
    Ops *ops;
};
struct Ptr
{
    Obj *p;
};
struct RefObj
{
    int pad[3];
    int count;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
};
struct Context
{
    char pad[0x23c];
    unsigned *table;
};
struct Source
{
    char pad[0x78];
    Context *context;
};
struct Interface
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void set(Context **, RefObj **, Value *, Value *);
    virtual void vf34();
    virtual void vf38();
    virtual void init(Context **, Ptr *);
};
struct Owner
{
    char pad[0x10];
    Interface iface;
};
Ptr *__fastcall FUN_00939640(void *, void *, Ptr *, unsigned);
RefObj *__fastcall FUN_00980310(unsigned **, void *, const char *, int, unsigned);
// Initializes an interface and assigns its width and height properties.
// From src/ThirdParty_Scaleform/0x009A4F00_FUN_009A4F00.cpp
// FUNCTION: 0x009A4F00
void __fastcall FUN_009A4F00(Owner *self, void *, Source *source)
{
    Context **context = &source->context;
    Context *c;
    ((Ptr * (__thiscall *)(void *, Ptr *, unsigned)) FUN_00939640)(*context, (Ptr *)&source, 30);
    Interface *iface = &self->iface;
    iface->init(context, (Ptr *)source);
    if (source)
        ((Obj *)source)->ops->release((Obj *)source, 0);
    Value &value = *(Value *)&source;
    Value result;
    c = *context;
    value.type = 4;
    result.type = 10;
    RefObj *key =
        ((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned)) FUN_00980310)(&c->table, "width", 5, 0);
    ++key->count;
    iface->set(context, &key, &result, &value);
    {
        RefObj *k = key;
        --k->count;
        if (!*(&k->count))
            k->FUN_009802B0();
    }
    if (result.type >= 5)
        result.FUN_00983360();
    c = *context;
    value.type = 4;
    result.type = 10;
    key = ((RefObj * (__thiscall *)(unsigned **, const char *, int, unsigned)) FUN_00980310)(&c->table, "height", 6, 0);
    ++key->count;
    iface->set(context, &key, &result, &value);
    {
        RefObj *k = key;
        --k->count;
        if (!*(&k->count))
            k->FUN_009802B0();
    }
    if (result.type >= 5)
        result.FUN_00983360();
}

#include "gfx/GMemory.h"
#include <windows.h>
#include <string.h>
struct GStringData
{
    int unk0;
    int unk4;
    LONG refs;
    char text[1];
};
// Compares two values and releases their string data.
// From src/ThirdParty_Scaleform/0x009A9B10_FUN_009A9B10.cpp
// FUNCTION: 0x009A9B10
bool FUN_009A9B10(int a, GStringData *b, int c, int d, GStringData *e)
{
    bool result = a == d && strcmp(b->text, e->text) == 0;
    if (InterlockedExchangeAdd(&b->refs, -1) - 1 == 0)
        GMemory::Free(b);
    if (InterlockedExchangeAdd(&e->refs, -1) - 1 == 0)
        GMemory::Free(e);
    return result;
}

struct GASObjectInterface;
struct GASEnvironment;

struct GASValue
{
    void *unk0;
    void *unk4;
    unsigned char unk8;
    void FUN_00980E00(const GASValue *, unsigned char);
};

struct Compare
{
    GASObjectInterface *object;
    unsigned flags;
    GASValue function;
    GASEnvironment *env;
    void *unk18;

    int FUN_009B73F0(GASValue *, GASValue *);
    __forceinline bool Less(GASValue *a, GASValue *b)
    {
        return FUN_009B73F0(a, b) < 0;
    }

    __forceinline Compare(const Compare &src) : object(src.object), flags(src.flags)
    {
        function.FUN_00980E00(&src.function, 0);
        env = src.env;
        unk18 = src.unk18;
    }
};

struct Array
{
    GASValue **data;
    unsigned count;
};

void __fastcall FUN_00980BF0(GASValue *) throw();

static __forceinline void Swap(GASValue *&a, GASValue *&b)
{
    GASValue *temp = a;
    a = b;
    b = temp;
}

// Sorts the array with the supplied comparator, using insertion sort for small
// partitions.
void FUN_009B79E0(Array *a, Compare context, int end)
{
    if (!end)
        end = a->count;
    if (end < 2)
    {
        FUN_00980BF0(&context.function);
        return;
    }

    int stack[80];
    int *top = stack;
    int lo = 0;
    int left;
    for (;;)
    {
        left = lo;
        if (end - lo > 9)
        {
            int mid = (end - lo) / 2 + lo;
            Swap(a->data[left++], a->data[mid]);

            int right = end - 1;
            if (context.Less(a->data[right], a->data[left]))
                Swap(a->data[right], a->data[left]);
            if (context.Less(a->data[lo], a->data[left]))
                Swap(a->data[lo], a->data[left]);
            if (context.Less(a->data[right], a->data[lo]))
                Swap(a->data[right], a->data[lo]);

            for (;;)
            {
                do
                {
                    ++left;
                } while (context.Less(a->data[left], a->data[lo]));
                do
                {
                    --right;
                } while (context.Less(a->data[lo], a->data[right]));
                if (left > right)
                    break;
                Swap(a->data[left], a->data[right]);
            }
            Swap(a->data[lo], a->data[right]);

            if (right - lo > end - left)
            {
                top[0] = lo;
                top[1] = right;
                lo = left;
            }
            else
            {
                top[0] = left;
                top[1] = end;
                end = right;
            }
            top += 2;
            continue;
        }

        ++left;
        int j = lo;
        while (left < end)
        {
            while (context.Less(a->data[j + 1], a->data[j]))
            {
                Swap(a->data[j + 1], a->data[j]);
                if (j == lo)
                    break;
                --j;
            }
            j = left;
            ++left;
        }

        if (top <= stack)
            break;
        top -= 2;
        lo = top[0];
        end = top[1];
    }
    FUN_00980BF0(&context.function);
}

struct GASArrayObject
{
    int pad0[13];
    GASValue **values;
    unsigned size;
    void FUN_009B7E90(const Compare &cmp);
};

// Sorts a nonempty array with a copy of the supplied comparison context.
// From src/ThirdParty_Scaleform/0x009B7E90_FUN_009B7E90.cpp
// FUNCTION: 0x009B7E90
void GASArrayObject::FUN_009B7E90(const Compare &cmp)
{
    if (size > 0)
    {
        Array range;
        range.data = values;
        range.count = size;
        FUN_009B79E0(&range, cmp, 0);
    }
}

class GASObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool vfunction7(int a, int *b, unsigned char *out);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual int vf34(char *p, int value);
};

struct GASStringContext
{
    bool FUN_0092A6D0(int value, const char *name);
};
struct ContextOwner
{
    int pad[0x78 / 4];
    GASStringContext context;
};
struct Output
{
    int FUN_00983360();
};
struct AvailableObject
{
    int pad[0xd4 / 4];
    int value;
};

struct GASExternalInterfaceCtorFunction : GASObject
{
    bool vfunction7(int a, int *b, unsigned char *out);
};

AvailableObject *__fastcall FUN_00930D10(char *object);

// Checks for the special "available" property and writes its result.
// From src/ThirdParty_Scaleform/0x009CB400_FUN_009CB400.cpp
// FUNCTION: 0x009CB400
bool GASExternalInterfaceCtorFunction::vfunction7(int a, int *b, unsigned char *out)
{
    if (((ContextOwner *)a)->context.FUN_0092A6D0((int)b, "available"))
    {
        AvailableObject *object = FUN_00930D10((char *)a);
        int flag = object->value;
        ((Output *)out)->FUN_00983360();
        out[4] = flag != 0;
        out[0] = 2;
        return 1;
    }
    return GASObject::vfunction7(a, b, out);
}

struct Point
{
    unsigned x, y, flags;
};
struct Node
{
    unsigned a, b, x, y;
    int e;
    unsigned f, g;
};
struct Pair
{
    unsigned a, b;
};
struct PageTable
{
    unsigned count, capacity, unk8;
    Pair **pages;
    int unk10;
    void FUN_009E2760(unsigned);
    __forceinline void add(Pair p)
    {
        unsigned page = count >> 4;
        if (page >= capacity)
            FUN_009E2760(page);
        pages[page][count & 15] = p;
        ++count;
    }
};
struct Storage
{
    unsigned count, capacity, unk8;
    Node **pages;
    int unk10;
    void FUN_009E27D0(unsigned);
    __forceinline void add(Node node)
    {
        unsigned page = count >> 8;
        if (page >= capacity)
            FUN_009E27D0(page);
        pages[page][count & 255] = node;
        ++count;
    }
};
void FUN_009E2740();
void __cdecl FUN_009E2840(void *, void (*)(), int);
void __fastcall FUN_009E2F20(char *);
__forceinline Point &getPoint(Point **pages, unsigned n)
{
    return pages[n >> 8][n & 255];
}
struct S
{
    unsigned x, y, index, limitX, limitY;
    unsigned count, cap, unk1c;
    Point **points;
    int unk24;
    unsigned outCount;
    char pad2c[0x10];
    PageTable output;
    Storage nodes;
    void FUN_009E2FD0(unsigned, unsigned);
    void FUN_009E30C0();
};
// Sorts points and builds groups of connected entries.
// From src/ThirdParty_Scaleform/0x009E30C0_FUN_009E30C0.cpp
// FUNCTION: 0x009E30C0
void S::FUN_009E30C0()
{
    outCount = 0;
    output.count = 0;
    nodes.count = 0;
    if (count)
    {
        FUN_009E2840(&count, FUN_009E2740, 0);
        limitX = getPoint(points, count - 1).x;
        limitY = getPoint(points, count - 1).y;
        index = 0;
        do
        {
            unsigned old = index;
            nodes.count = 0;
            Node node = {0, 0, x, y, -1, (unsigned)-1, (unsigned)-1};
            nodes.add(node);
            FUN_009E2FD0(0, 0);
            if (index > old)
            {
                Pair pair;
                pair.a = outCount;
                FUN_009E2F20((char *)this);
                pair.b = outCount - pair.a;
                output.add(pair);
            }
        } while (index < count);
    }
}
