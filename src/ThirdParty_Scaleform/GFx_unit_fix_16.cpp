#include <new>
#include <intrin.h>

// From src/ThirdParty_Scaleform/0x009CC340_FUN_009CC340.cpp
// best attempt, score 4 (0 = match), openai:gpt-6.1-terra: 19 checks; best
// score 4: only register choices differ at +0x52 (edx vs eax) and +0x90 (eax vs
// ecx). Direct temporary &GASValue() plus do/while and scoped array pointer
// matched structure; context local did not affect registers.
namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct State;
void __fastcall FUN_00980BF0(State *);
struct GASValue
{
    void *unk0;
    void *unk4;
    unsigned char unk8;
    GASValue *FUN_00983020(GASValue *, unsigned) throw();
    __forceinline GASValue() throw()
    {
    }
    __forceinline ~GASValue() throw()
    {
        FUN_00980BF0((State *)this);
    }
};
#pragma pack(push, 4)
struct Value
{
    unsigned char type;
    char pad[3];
    double number;
    int unkC;
    void FUN_00983360();
    double FUN_00983A20(void *);
    void FUN_00983480(const Value *);
};
#pragma pack(pop)
struct GFxArrayData
{
    Value *data;
    unsigned size;
    unsigned capacity;
    void FUN_00924320(unsigned);
};
struct GFxCharacterHandle
{
    int refs;
    ~GFxCharacterHandle();
};
struct ScaleformThing;
struct ScaleformObject
{
    unsigned Add(ScaleformThing *);
};
struct Source;
struct Params;
struct Context;
struct FUN_009CBE80_Class
{
    int pad0[8];
    GFxArrayData array;
    int unk2C;
    float unk30;
    int unk34;
    GFxCharacterHandle *unk38;
    unsigned char unk3C, unk3D;
    char pad3E[2];
    FUN_009CBE80_Class(GASValue *, Source *) throw();
    static void *operator new(unsigned n) throw()
    {
        return GMemory::Alloc(n);
    }
};
struct ScaleformThing
{
    void Update(ScaleformObject *);
};
struct Source
{
    int pad[30];
};
struct Dispatch
{
    void *slots[21];
    void *(__thiscall *get)(void *);
};
struct Object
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
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void *get();
};
struct Context
{
    int pad[29];
    Object *object;
    Source source;
    __forceinline Source *GetSource()
    {
        return &source;
    }
};
struct Params
{
    int pad0;
    Value *result;
    int pad8[4];
    Context *context;
    int count;
    Value *FUN_00983430(unsigned) throw();
};
void *__fastcall FUN_0097DC20(void *);
ScaleformObject *__fastcall FUN_00930D10(Context *);
__forceinline GASValue *extract(Params *p, const GASValue &tmp, unsigned flags) throw()
{
    return ((GASValue *)p->FUN_00983430(0))->FUN_00983020((GASValue *)&tmp, flags);
}
// Creates and registers a timed object using the supplied arguments.
// FUNCTION: 0x009CC340
void FUN_009CC340(Params *p)
{
    Value *result = p->result;
    result->FUN_00983360();
    result->type = 0;
    if (p->count >= 2)
    {
        Value *arg = p->FUN_00983430(0);
        if (arg->type == 8 || arg->type == 11)
        {
            FUN_009CBE80_Class *object = new FUN_009CBE80_Class(
                ((GASValue *)p->FUN_00983430(0))->FUN_00983020(&GASValue(), (unsigned)p->context),
                p->context->GetSource());
            Context *context = p->context;
            Object *dispatch = context->object;
            if (dispatch)
            {
                GFxCharacterHandle *pair = (GFxCharacterHandle *)FUN_0097DC20(dispatch->get());
                if (pair)
                    ++pair->refs;
                GFxCharacterHandle *old = object->unk38;
                if (old && --old->refs <= 0)
                {
                    old->~GFxCharacterHandle();
                    GMemory::Free(old);
                }
                object->unk38 = pair;
            }
            object->unk2C = (int)p->FUN_00983430(1)->FUN_00983A20(p->context);
            object->unk3D = 1;
            int i = 2;
            if (i < p->count)
            {
                GFxArrayData *arr = &object->array;
                do
                {
                    Value *v = p->FUN_00983430(i);
                    unsigned n = arr->size + 1;
                    arr->FUN_00924320(n);
                    arr->data[n - 1].FUN_00983480(v);
                    ++i;
                } while (i < p->count);
            }
            ScaleformObject *so = FUN_00930D10(p->context);
            int id = so->Add((ScaleformThing *)object);
            Value *out = p->result;
            if (out->type >= 5)
                out->FUN_00983360();
            out->type = 3;
            out->number = (double)id;
            ((ScaleformThing *)object)->Update(so);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009DF1C0_FUN_009DF1C0.cpp
struct Key_9DF1C0
{
    unsigned a;
    union {
        unsigned middle;
        struct
        {
            unsigned short b;
            unsigned char c, d;
        };
    };
    union {
        unsigned tail;
        struct
        {
            unsigned char e, f, g;
            signed char h;
        };
    };
};

__forceinline unsigned Hash_9DF1C0(const Key_9DF1C0 &k)
{
    return (k.h & 0xff) ^ (k.f * 2) ^ k.g ^ k.e ^ k.d ^ k.c ^ k.b ^ (k.a >> 6) ^ k.a;
}

struct Pair_9DF1C0
{
    const Key_9DF1C0 &key;
    const unsigned &value;
};

struct Value_9DF1C0
{
    Key_9DF1C0 key;
    unsigned value;

    __forceinline Value_9DF1C0(const Pair_9DF1C0 &p)
    {
        const Key_9DF1C0 &source = p.key;
        key.a = source.a;
        key.middle = source.middle;
        _ReadBarrier();
        const unsigned &v = p.value;
        key.tail = source.tail;
        value = v;
    }

    __forceinline void operator=(const Pair_9DF1C0 &p)
    {
        key = p.key;
        value = p.value;
    }
};

struct Entry_9DF1C0
{
    unsigned next;
    Value_9DF1C0 value;

    __forceinline Entry_9DF1C0(const Entry_9DF1C0 &other) : next(other.next), value(other.value)
    {
    }
};

struct Table_9DF1C0
{
    unsigned count, mask;
    Entry_9DF1C0 entries[1];
};

class Holder
{
  public:
    Table_9DF1C0 *table;
    void FUN_009DD3C0(unsigned);
    void FUN_009DF1C0(const Pair_9DF1C0 &, unsigned);
};

// Inserts a key and value, relocating an occupied entry and repairing its
// collision chain.
// FUNCTION: 0x009DF1C0
void Holder::FUN_009DF1C0(const Pair_9DF1C0 &pair, unsigned hash)
{
    if (!table)
    {
        FUN_009DD3C0(8);
    }
    else if (table->count * 5 > table->mask * 4 + 4)
    {
        FUN_009DD3C0(table->mask * 2 + 2);
    }

    hash &= table->mask;
    ++table->count;
    Table_9DF1C0 *const t = table;
    Entry_9DF1C0 *entry = &t->entries[hash];
    if (entry->next == -2)
    {
        Value_9DF1C0 incoming(pair);
        entry->next = -1;
        _WriteBarrier();
        entry->value = incoming;
        return;
    }

    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);

    Entry_9DF1C0 *freeEntry = &t->entries[freeIndex];
    unsigned home = Hash_9DF1C0(entry->value.key) & t->mask;
    if (home == hash)
    {
        if (freeEntry)
        {
            freeEntry->Entry_9DF1C0::Entry_9DF1C0(*entry);
        }
        entry->value = pair;
        entry->next = freeIndex;
    }
    else
    {
        unsigned oldHome = Hash_9DF1C0(entry->value.key) & t->mask;
        Entry_9DF1C0 *prev = &t->entries[oldHome];
        while (prev->next != hash)
        {
            prev = &t->entries[prev->next];
        }
        if (freeEntry)
        {
            freeEntry->Entry_9DF1C0::Entry_9DF1C0(*entry);
        }
        prev->next = freeIndex;
        entry->value = pair;
        entry->next = -1;
    }
}

// From src/ThirdParty_Scaleform/0x009DFED0_FUN_009DFED0.cpp
namespace GMemory
{
void __stdcall Free(void *);
}
struct FUN_009D0C90
{
    void Dispose();
};
struct Holder_9DFED0;
struct Buffer_9DFED0;
class GFxGlyphRasterCache;
void __fastcall FUN_009DEF50(GFxGlyphRasterCache *);
void __fastcall FUN_009D78F0(Holder_9DFED0 *);
void __fastcall FUN_009DD130(Buffer_9DFED0 *);
void __fastcall FUN_009DD1E0(Buffer_9DFED0 *);
struct GTexture
{
    struct ChangeHandler
    {
        virtual ~ChangeHandler()
        {
        }
        char pad[0x10];
    };
};
struct Entry_9DFED0
{
    void *pad[2];
    void(__fastcall **vtable)(Entry_9DFED0 *, int);
};
class GFxGlyphRasterCache
{
  public:
    ~GFxGlyphRasterCache();
    char data[0x7ac];
};
// Releases the object's owned buffers and embedded resources.
// FUNCTION: 0x009DFED0
GFxGlyphRasterCache::~GFxGlyphRasterCache()
{
    char *p = (char *)this;
    FUN_009DEF50(this);
    FUN_009D78F0((Holder_9DFED0 *)(p + 0x7a8));
    if (*(void **)(p + 0x7a4))
        GMemory::Free(*(void **)(p + 0x7a4));
    FUN_009DD1E0((Buffer_9DFED0 *)(p + 0x78c));
    FUN_009DD130((Buffer_9DFED0 *)(p + 0x748));
    if (*(void **)(p + 0x710))
        GMemory::Free(*(void **)(p + 0x710));
    if (*(void **)(p + 0x704))
        GMemory::Free(*(void **)(p + 0x704));
    ((FUN_009D0C90 *)(p + 0x6e8))->Dispose();
    if (*(void **)(p + 0x6e4))
        GMemory::Free(*(void **)(p + 0x6e4));
    ((FUN_009D0C90 *)(p + 0x6c8))->Dispose();
    ((FUN_009D0C90 *)(p + 0x6b4))->Dispose();
    if (*(void **)(p + 0x37c))
        GMemory::Free(*(void **)(p + 0x37c));
    if (*(void **)(p + 0x370))
        GMemory::Free(*(void **)(p + 0x370));
    ((FUN_009D0C90 *)(p + 0x354))->Dispose();
    if (*(void **)(p + 0x350))
        GMemory::Free(*(void **)(p + 0x350));
    ((FUN_009D0C90 *)(p + 0x30c))->Dispose();
    ((FUN_009D0C90 *)(p + 0x2f8))->Dispose();
    if (*(void **)(p + 0x2ec))
        GMemory::Free(*(void **)(p + 0x2ec));
    if (*(void **)(p + 0x2e0))
        GMemory::Free(*(void **)(p + 0x2e0));
    Entry_9DFED0 *e = *(Entry_9DFED0 **)(p + 0x2d4);
    if (e)
        e->vtable[1](e, 0);
    e = *(Entry_9DFED0 **)(p + 0x2bc);
    if (e)
        e->vtable[1](e, 0);
    int i = 31;
    GTexture::ChangeHandler *h = (GTexture::ChangeHandler *)(p + 0x2c0);
    do
    {
        --h;
        --i;
        h->GTexture::ChangeHandler::~ChangeHandler();
    } while (i >= 0);
    if (*(void **)(p + 0x38))
        GMemory::Free(*(void **)(p + 0x38));
    ((FUN_009D0C90 *)(p + 0x1c))->Dispose();
}
