#include "gfx/GRenderer.h"
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include <math.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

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
