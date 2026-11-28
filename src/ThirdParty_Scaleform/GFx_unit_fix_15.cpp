#include "GASEnvironment.h"
#define State FnCallState
#define GFxLogConstants FnCallLogConstants
#define GFxLogBase FnCallLogBase
#include "GASFnCall.h"
#undef GFxLogBase
#undef GFxLogConstants
#undef State
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include <math.h>
#include <intrin.h>
#include "GFxGlyphRasterCache/TextureEventHandler.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)

// From src/ThirdParty_Scaleform/0x009CBE00_FUN_009CBE00.cpp
struct Value_9CBE00
{
    double FUN_00983A20(char *);
};
struct Context_9CBE00
{
    void FUN_0094E750(int);
};
struct State_9CBE00
{
    char pad[0x18];
    char *unk18;
    int unk1C;
    Value_9CBE00 *FUN_00983430(unsigned);
};
Context_9CBE00 *__fastcall FUN_00930D10(char *);
// Applies an integer argument to the object obtained from the state.
// FUNCTION: 0x009CBE00
void FUN_009CBE00(State_9CBE00 *state)
{
    if (state->unk1C >= 1)
    {
        Context_9CBE00 *obj = FUN_00930D10(state->unk18);
        double value = state->FUN_00983430(0)->FUN_00983A20(state->unk18);
        union {
            double d;
            unsigned __int64 u;
        } bits;
        bits.d = value;
        if ((bits.u & 0x7ff0000000000000ui64) != 0x7ff0000000000000ui64 || (bits.u & 0x000fffffffffffffui64) == 0)
            obj->FUN_0094E750((int)value);
    }
}

// From src/ThirdParty_Scaleform/0x009CC4C0_FUN_009CC4C0.cpp
// These headers use the same internal names for independently defined types.

void *__stdcall FUN_00419220(unsigned size) throw();
struct ScaleformObject_9CC4C0;
struct RefThing_9CC4C0;

struct RefObj_9CC4C0
{
    int pad0[3];
    int refs;
    void FUN_009802B0() throw();

    __forceinline void Release() throw()
    {
        --refs;
        if (refs == 0)
            FUN_009802B0();
    }
};

struct Counted_9CC4C0
{
    RefObj_9CC4C0 *p;
    Counted_9CC4C0() throw()
    {
    }
    __forceinline ~Counted_9CC4C0() throw()
    {
        p->Release();
    }
};

struct FunctionReference_9CC4C0 : FnCallState
{
    FunctionReference_9CC4C0() throw()
    {
    }
    __forceinline ~FunctionReference_9CC4C0() throw()
    {
        FUN_00980BF0();
    }
};

// Argument values occupy 16-byte stack slots. GASValue also describes
// the 12-byte function reference returned by the conversion routine.
struct TimerValue_9CC4C0 : Value
{
    Counted_9CC4C0 *FUN_00983980(Counted_9CC4C0 *, GASEnvironment *, int) const throw();
    RefThing_9CC4C0 *FUN_00983120(GASEnvironment *) throw();
    struct GFxASCharacter *FUN_00982CA0(GASEnvironment *) throw();
    double FUN_00983A20(GASEnvironment *) throw();
    void FUN_00983480(const Value *) throw();
};

struct TimerArguments_9CC4C0 : GASFnCall
{
    __forceinline bool HasArguments(int index) const
    {
        return unk1C > index;
    }
    TimerValue_9CC4C0 *FUN_00983430(unsigned index) throw();
};

struct Result_9CC4C0
{
    int refs;
    void FUN_0097B320();
};

struct GFxASCharacter;
struct GFxCharacter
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
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual GFxASCharacter *get();
};

struct GFxASCharacter : GFxCharacter
{
    Result_9CC4C0 *FUN_0097DC20();
};

struct Source_9CC4C0
{
    RefObj_9CC4C0 **unk0;
};

struct TimerEnvironment_9CC4C0 : GASEnvironment
{
    __forceinline Source_9CC4C0 *GetSource()
    {
        return reinterpret_cast<Source_9CC4C0 *>(&unk78);
    }
    __forceinline GFxCharacter *GetProvider()
    {
        return static_cast<GFxCharacter *>(unk74);
    }
};

struct Item_9CC4C0
{
    int pad0[8];
    GFxArrayData array;
    int interval;
    float unk30;
    unsigned sequence;
    Result_9CC4C0 *result;
    int unk3C;

    Item_9CC4C0 *FUN_009CBE80(const GASValue *, Source_9CC4C0 *) throw();
    Item_9CC4C0 *FUN_009CBEE0(RefThing_9CC4C0 *, const Counted_9CC4C0 *) throw();
    Item_9CC4C0 *FUN_009CBF60(GFxASCharacter *, const Counted_9CC4C0 *) throw();
    void FUN_00956050();
    void FUN_009CBD50(ScaleformObject_9CC4C0 *);
};

struct ScaleformObject_9CC4C0
{
    unsigned Add(Item_9CC4C0 *);
};

ScaleformObject_9CC4C0 *__fastcall FUN_00930D10(GASEnvironment *);

// Registers a timer for a function or named method and returns its numeric ID.
// FUNCTION: 0x009CC4C0
void FUN_009CC4C0(GASFnCall *call)
{
    Value *out = reinterpret_cast<Value *>(call->unk04);
    out->FUN_00983360();
    out->type = 0;
    if (call->unk1C < 2)
        return;

    int intervalIndex = 1;
    Item_9CC4C0 *item;
    unsigned char type = static_cast<TimerArguments_9CC4C0 *>(call)->FUN_00983430(0)->type;
    if (type == 8)
        goto makeFunction;
    if (type == 11)
    {
    makeFunction:
        Item_9CC4C0 *p = static_cast<Item_9CC4C0 *>(FUN_00419220(sizeof(Item_9CC4C0)));
        item = p ? p->FUN_009CBE80(
                       reinterpret_cast<GASValue *>(static_cast<TimerArguments_9CC4C0 *>(call)->FUN_00983430(0))
                           ->FUN_00983020(reinterpret_cast<GASValue *>(&FunctionReference_9CC4C0()), call->unk18),
                       reinterpret_cast<TimerEnvironment_9CC4C0 *>(call->unk18)->GetSource())
                 : 0;
    }
    else if (static_cast<TimerArguments_9CC4C0 *>(call)->FUN_00983430(0)->type == 6)
    {
        Item_9CC4C0 *p = static_cast<Item_9CC4C0 *>(FUN_00419220(sizeof(Item_9CC4C0)));
        item = p ? p->FUN_009CBEE0(static_cast<TimerArguments_9CC4C0 *>(call)->FUN_00983430(0)->FUN_00983120(
                                       reinterpret_cast<GASEnvironment *>(call->unk18)),
                                   static_cast<TimerArguments_9CC4C0 *>(call)->FUN_00983430(1)->FUN_00983980(
                                       &Counted_9CC4C0(), reinterpret_cast<GASEnvironment *>(call->unk18), -1))
                 : 0;
        intervalIndex = 2;
    }
    else if (static_cast<TimerArguments_9CC4C0 *>(call)->FUN_00983430(0)->type == 7)
    {
        Item_9CC4C0 *p = static_cast<Item_9CC4C0 *>(FUN_00419220(sizeof(Item_9CC4C0)));
        item = p ? p->FUN_009CBF60(static_cast<TimerArguments_9CC4C0 *>(call)->FUN_00983430(0)->FUN_00982CA0(
                                       reinterpret_cast<GASEnvironment *>(call->unk18)),
                                   static_cast<TimerArguments_9CC4C0 *>(call)->FUN_00983430(1)->FUN_00983980(
                                       &Counted_9CC4C0(), reinterpret_cast<GASEnvironment *>(call->unk18), -1))
                 : 0;
        intervalIndex = 2;
    }
    else
    {
        return;
    }

    int i = intervalIndex;
    if (!static_cast<TimerArguments_9CC4C0 *>(call)->HasArguments(i))
    {
        if (item)
        {
            item->FUN_00956050();
            GMemory::Free(item);
        }
        return;
    }

    GFxCharacter *provider = reinterpret_cast<TimerEnvironment_9CC4C0 *>(call->unk18)->GetProvider();
    if (provider)
    {
        Result_9CC4C0 *handle = provider->get()->FUN_0097DC20();
        if (handle)
            ++handle->refs;
        Result_9CC4C0 *old = item->result;
        if (old && --old->refs <= 0)
        {
            old->FUN_0097B320();
            GMemory::Free(old);
        }
        item->result = handle;
    }

    TimerValue_9CC4C0 *number = static_cast<TimerArguments_9CC4C0 *>(call)->FUN_00983430(i);
    item->interval = (int)number->FUN_00983A20(reinterpret_cast<GASEnvironment *>(call->unk18));
    ++i;
    if (i < call->unk1C)
    {
        GFxArrayData *array = &item->array;
        do
        {
            TimerValue_9CC4C0 *value = static_cast<TimerArguments_9CC4C0 *>(call)->FUN_00983430(i);
            unsigned n = array->size + 1;
            array->FUN_00924320(n);
            (static_cast<TimerValue_9CC4C0 *>(array->data) + n - 1)->FUN_00983480(value);
            ++i;
        } while (i < call->unk1C);
    }

    ScaleformObject_9CC4C0 *owner = FUN_00930D10(reinterpret_cast<GASEnvironment *>(call->unk18));
    int id = owner->Add(item);
    out = reinterpret_cast<Value *>(call->unk04);
    if (out->type >= 5)
        out->FUN_00983360();
    out->type = 3;
    *reinterpret_cast<double *>(out->pad + 3) = (double)id;
    item->FUN_009CBD50(owner);
}

// From src/ThirdParty_Scaleform/0x009DBAF0_FUN_009DBAF0.cpp
// Appends and initializes an entry when needed, then forwards the current
// entry.
struct ItemArray_9DBAF0
{
    int *items;
    int count;
    void FUN_00947970(int newCount);
};

struct RecordCollection_9DBAF0
{
    int pad[26];
    ItemArray_9DBAF0 array;
};
__forceinline ItemArray_9DBAF0 *GetArray_9DBAF0(RecordCollection_9DBAF0 *c)
{
    return &c->array;
}

struct Entry_9DBAF0
{
    void FUN_009CFA20(void *source);
};

struct Owner_9DBAF0
{
    int pad0[4];
    RecordCollection_9DBAF0 *collection;
    int pad14[2];
    int lastCount;
    int pad20[27];
    unsigned char pad8c;
    unsigned char initialized;
};

void __fastcall FUN_009CEF90(Owner_9DBAF0 *self);

// FUNCTION: 0x009DBAF0
void __fastcall FUN_009DBAF0(Owner_9DBAF0 *self)
{
    if (!self->initialized)
    {
        RecordCollection_9DBAF0 *c = self->collection;
        ItemArray_9DBAF0 *a = GetArray_9DBAF0(c);
        int n = a->count + 1;
        a->FUN_00947970(n);
        Entry_9DBAF0 *entry = (Entry_9DBAF0 *)((char *)a->items + n * 0x18 - 0x18);
        entry->FUN_009CFA20((char *)self + 0x74);
        self->lastCount = c->array.count;
    }
    RecordCollection_9DBAF0 *c = self->collection;
    Entry_9DBAF0 *entry = (Entry_9DBAF0 *)((char *)*(int **)((char *)c + 0x68) + c->array.count * 0x18 - 0x18);
    FUN_009CEF90((Owner_9DBAF0 *)entry);
}

// From src/ThirdParty_Scaleform/0x009DBBB0_FUN_009DBBB0.cpp
struct GFxFillStyle
{
    void SetImageFill(unsigned char, GRefCountBaseImpl *, unsigned *);
};
GFxFillStyle *FUN_009DBA80();

// FUNCTION: 0x009DBBB0
void __stdcall FUN_009DBBB0(unsigned char p1, GRefCountBaseImpl *p2, unsigned *p3)
{
    GFxFillStyle *p = FUN_009DBA80();
    if (p)
        p->SetImageFill(p1, p2, p3);
}

// From src/ThirdParty_Scaleform/0x009DD520_FUN_009DD520.cpp
struct Key_9DD520
{
    unsigned a;
    unsigned short b;
    unsigned char c, d, e, f, g;
    signed char h;
};
struct Entry_9DD520
{
    int next;
    Key_9DD520 key;
    int extra;
};
struct Table_9DD520
{
    int unused;
    unsigned mask;
    Entry_9DD520 entries[1];
};
struct HashTable
{
    Table_9DD520 *table;
    unsigned FUN_009DD520(const Key_9DD520 *key, unsigned index);
};
static __forceinline unsigned hash_9DD520(const Key_9DD520 &k)
{
    return (k.h & 0xffu) ^ (k.f * 2u) ^ k.g ^ k.e ^ k.d ^ k.c ^ k.b ^ (k.a >> 6) ^ k.a;
}
// Finds a key in a hash_9DD520 bucket's chain.
// FUNCTION: 0x009DD520
unsigned HashTable::FUN_009DD520(const Key_9DD520 *key, unsigned index)
{
    unsigned result = index;
    Table_9DD520 *t = table;
    Entry_9DD520 *e = &t->entries[result];
    if (e->next != -2 && (hash_9DD520(e->key) & t->mask) == index)
    {
        do
        {
            if ((hash_9DD520(e->key) & t->mask) == index && e->key.a == key->a && e->key.b == key->b &&
                e->key.c == key->c && e->key.d == key->d && e->key.e == key->e && e->key.f == key->f &&
                e->key.g == key->g && e->key.h == key->h)
                return result;
            result = e->next;
            if (result == -1)
                break;
            e = &t->entries[result];
        } while (true);
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x009DED20_FUN_009DED20.cpp
struct Value_9DED20
{
    unsigned unk0;
    unsigned short unk4;
    unsigned char unk6, unk7, unk8, unk9, unkA;
    signed char unkB;
    unsigned unkC;
};
__forceinline unsigned Hash_9DED20(const Value_9DED20 &v)
{
    return (v.unkB & 0xff) ^ (v.unk9 * 2) ^ v.unkA ^ v.unk8 ^ v.unk7 ^ v.unk6 ^ v.unk4 ^ (v.unk0 >> 6) ^ v.unk0;
}
struct Entry_9DED20
{
    unsigned next;
    Value_9DED20 value;
    __forceinline Entry_9DED20(const Entry_9DED20 &o) : next(o.next), value(o.value)
    {
    }
};
struct Table_9DED20
{
    unsigned count, mask;
    Entry_9DED20 entries[1];
};
struct Holder
{
    Table_9DED20 *table;
    void FUN_009DD3C0(unsigned);
    void FUN_009DED20(const Value_9DED20 &, unsigned);
};
// Inserts an entry into a chained hash table.
// FUNCTION: 0x009DED20
void Holder::FUN_009DED20(const Value_9DED20 &value, unsigned hash)
{
    if (!table)
        FUN_009DD3C0(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_009DD3C0(table->mask * 2 + 2);
    hash &= table->mask;
    ++table->count;
    Table_9DED20 *t = table;
    Entry_9DED20 *entry = &t->entries[hash];
    if (entry->next == 0xfffffffe)
    {
        entry->next = 0xffffffff;
        entry->value = value;
        return;
    }
    unsigned freeIndex = hash;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != 0xfffffffe);
    Entry_9DED20 *freeEntry = &t->entries[freeIndex];
    Value_9DED20 &v = entry->value;
    unsigned home = Hash_9DED20(v) & t->mask;
    if (home == hash)
    {
        if (freeEntry)
            freeEntry->Entry_9DED20::Entry_9DED20(*entry);
        entry->value = value;
        entry->next = freeIndex;
    }
    else
    {
        Entry_9DED20 *prev = &t->entries[Hash_9DED20(entry->value) & t->mask];
        while (prev->next != hash)
            prev = &t->entries[prev->next];
        if (freeEntry)
            freeEntry->Entry_9DED20::Entry_9DED20(*entry);
        prev->next = freeIndex;
        entry->value = value;
        entry->next = 0xffffffff;
    }
}

// From src/ThirdParty_Scaleform/0x009DFD10_FUN_009DFD10.cpp
struct ScaleformSettings00947160;
ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *);
struct GRasterizer
{
    GRasterizer();
};
void *__fastcall FUN_009DC6F0(unsigned char *, float, float, float);
struct Stub9DEEE0
{
    Stub9DEEE0 *FUN_009DEEE0();
};
// Initializes cache entries and related state.
// FUNCTION: 0x009DFD10
GFxGlyphRasterCache::GFxGlyphRasterCache()
{
    int *self = (int *)this;
    ((float *)self)[5] = 0.0f;
    ((float *)self)[6] = 0.0f;
    ((volatile int &)self[0]) = 0;
    self[1] = 0;
    self[2] = 0;
    self[3] = 0;
    self[4] = 0;
    self[7] = 0;
    self[8] = 0;
    self[9] = 0;
    self[10] = 0;
    _ReadWriteBarrier();
    self[11] = 0x40;
    self[12] = 0;
    self[13] = 0;
    self[14] = 0;
    int n = 31;
    int *p = self + 18;
    do
    {
        ((GFxGlyphRasterCache::TextureEventHandler *)(p - 2))
            ->GFxGlyphRasterCache::TextureEventHandler::TextureEventHandler();
        p[-1] = 0;
        p[0] = -1;
        p += 5;
        --n;
    } while (n >= 0);
    int *q = self;
    q[0xaf] = 0;
    q[0xb0] = 0;
    q[0xb1] = 0;
    q[0xb2] = 0;
    q[0xb3] = 0;
    q[0xb4] = 0;
    q[0xb5] = 0;
    q[0xb6] = 0;
    q[0xb7] = 0;
    q[0xb8] = 0;
    _ReadWriteBarrier();
    q[0xb9] = 0;
    q[0xba] = 0;
    q[0xbb] = 0;
    FUN_00947160((ScaleformSettings00947160 *)(q + 0xbc));
    ((GRasterizer *)(q + 0xd0))->GRasterizer::GRasterizer();
    FUN_009DC6F0((unsigned char *)(q + 0xec), 0.5f, 0.22222222f, 0.05263158f);
    q[0x1ac] = 0x400;
    q[0x1ad] = 0;
    q[0x1ae] = 0;
    q[0x1af] = 0;
    q[0x1b0] = 0;
    q[0x1b1] = 0x40;
    q[0x1b2] = 0;
    q[0x1b3] = 0;
    q[0x1b4] = 0;
    q[0x1b5] = 0;
    q[0x1b6] = 0x40;
    q[0x1b7] = 0;
    q[0x1b8] = 0;
    q[0x1b9] = 0;
    q[0x1ba] = 0;
    q[0x1bb] = 0;
    q[0x1bc] = 0;
    q[0x1bd] = 0;
    q[0x1be] = 0x40;
    q[0x1bf] = 0;
    q[0x1c0] = 0;
    q[0x1c1] = 0;
    _ReadWriteBarrier();
    q[0x1c2] = 0;
    q[0x1c3] = 0;
    q[0x1c4] = 0;
    ((Stub9DEEE0 *)(q + 0x1cb))->FUN_009DEEE0();
    for (int k = 0; k < 32; k++)
    {
        q[0xf + k * 5] = 0;
        q[0x13 + k * 5] = 0;
    }
}

// From src/ThirdParty_Scaleform/0x009E3DF0_FUN_009E3DF0.cpp
struct Entry_9E3DF0
{
    char pad0[0x10];
    int unk10;
    unsigned unk14, unk18;
    char pad1[4];
    int unk20;
    char pad2[4];
    int unk28;
    unsigned unk2C;
};
struct List_9E3DF0
{
    unsigned count;
    int unk4;
    Entry_9E3DF0 **entries;
};
class ScaleformBuffer
{
  public:
    int unk0;
    char pad4[0xe8];
    int *unkEC;
    unsigned unkF0, unkF4;
    unsigned FUN_009E3DB0();
    void FUN_009E3DF0(List_9E3DF0 *);
};
// Clears the counters and updates each entry's accumulated state.
// FUNCTION: 0x009E3DF0
void ScaleformBuffer::FUN_009E3DF0(List_9E3DF0 *list)
{
    *unkEC = 0;
    for (unsigned i = unkF0; i <= unkF4; ++i)
        unkEC[i] = 0;
    unsigned prev = 0;
    for (unsigned i = 0; i < list->count; ++i)
    {
        Entry_9E3DF0 *e = list->entries[i];
        e->unk2C &= ~4;
        if (!(e->unk2C & 2))
        {
            unsigned k = e->unk14;
            unsigned j = e->unk18;
            if (!unk0)
            {
                unkEC[k] += e->unk10;
                unkEC[j] -= e->unk10;
            }
            else
            {
                unkEC[k] ^= 1;
                unkEC[j] ^= 1;
            }
            unsigned value = FUN_009E3DB0();
            e->unk28 = value;
            e->unk20 = prev;
            if (prev != value)
                e->unk2C |= 4;
            prev = value;
        }
    }
}

// From src/ThirdParty_Scaleform/0x009EC160_FUN_009EC160.cpp
template <class T> struct GPoint
{
    T x, y;
};
struct GMatrix2D
{
    void Transform(GPoint<float> *, const GPoint<float> &) const;
};
struct Sink_9EC160
{
    virtual void v0();
    virtual void v1(int, float, float, int);
    virtual void v2();
    virtual void v3();
    virtual void v4(int, unsigned);
    virtual void v5(int, unsigned);
};
struct Descriptor_9EC160
{
    int unk0;
    int unk4;
    Sink_9EC160 *unk8;
};
struct ArrayData_9EC160
{
    unsigned unk0, unk4;
    int unk8;
    Descriptor_9EC160 *unkC;
    void FUN_009E33E0(unsigned);
};
void __fastcall FUN_009E33E0(ArrayData_9EC160 *, void *, unsigned);
struct Dest_9EC160;
struct Entry_9EC160
{
    float x, y;
    unsigned color;
};
struct Style_9EC160
{
    char type;
    char pad[3];
    unsigned color;
    char rest[32];
};
class Owner
{
  public:
    unsigned count;
    char pad4[8];
    Entry_9EC160 **chunks;
    char pad10[0x74];
    Style_9EC160 *styles;
    int styleCount;
    char pad8c[4];
    unsigned color;
    void Fill(void *, Dest_9EC160 *);
    bool FUN_009EC160(ArrayData_9EC160 *, Dest_9EC160 *, GMatrix2D *);
};
// Transforms vertices and writes their colors to the destination.
// FUNCTION: 0x009EC160
bool Owner::FUN_009EC160(ArrayData_9EC160 *out, Dest_9EC160 *dest, GMatrix2D *matrix)
{
    out->FUN_009E33E0(count);
    int n = styles ? styleCount : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry_9EC160 *e = &chunks[i >> 6][i & 63];
        GPoint<float> src, p;
        src.x = e->x;
        int index = out->unkC->unk4 * i + out->unk8;
        src.y = e->y;
        Sink_9EC160 *sink = out->unkC->unk8;
        matrix->Transform(&p, src);
        if (fabs(p.x) > 32767.0)
        {
            if (p.x > 32767.0)
                p.x = 32767.0f;
            else
                p.x = -32768.0f;
        }
        if (fabs(p.y) > 32767.0)
        {
            if (p.y > 32767.0)
                p.y = 32767.0f;
            else
                p.y = -32768.0f;
        }
        sink->v1(index, p.x, p.y, 0);
        unsigned c = e->color;
        if (c == 0xffffffff)
            sink->v5(index, color);
        else
        {
            int k = c & 0xbfffffff;
            if (k >= n)
                sink->v4(index, 0xffffffff);
            else if (!styles[k].type)
            {
                unsigned orig = styles[k].color;
                unsigned v = orig;
                unsigned char *b = (unsigned char *)&v;
                b[0] = (unsigned char)(orig >> 16);
                b[2] = (unsigned char)orig;
                sink->v4(index, v);
            }
            sink->v5(index, color | 0xff000000);
        }
    }
    Fill(out, dest);
    return true;
}
