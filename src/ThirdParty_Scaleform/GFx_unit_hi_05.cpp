#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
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
    void FUN_0099F3F0(unsigned *, unsigned);
};
// Inserts a value into the hash table, relocating a colliding entry when
// needed.
// From src/ThirdParty_Scaleform/0x0099F3F0_FUN_0099F3F0.cpp
// FUNCTION: 0x0099F3F0
void HashTable::FUN_0099F3F0(unsigned *value, unsigned hash)
{
    if (!table)
        FUN_0099EB90(8);
    else if (table->count * 5 > table->mask * 4 + 4)
        FUN_0099EB90(table->mask * 2 + 2);
    Table *header = table;
    unsigned index = (volatile unsigned &)hash;
    _ReadWriteBarrier();
    index &= header->mask;
    _ReadWriteBarrier();
    header->count++;
    Table *t = table;
    Entry *e = &t->entries[index];
    unsigned next = e->next;
    if (next == -2)
    {
        unsigned v = *value;
        e->next = -1;
        _ReadWriteBarrier();
        e->value = v;
        e->hash = index;
        return;
    }
    unsigned freeIndex = index;
    do
    {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != -2);
    Entry *freeEntry = &t->entries[freeIndex];
    if (e->hash == index)
    {
        if (freeEntry)
        {
            freeEntry->next = next;
            freeEntry->hash = e->hash;
            freeEntry->value = e->value;
        }
        e->value = *value;
        e->next = freeIndex;
        e->hash = index;
    }
    else
    {
        Entry *prev = &t->entries[e->hash];
        while (prev->next != index)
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
        e->hash = index;
    }
}

#include <intrin.h>
struct RefObj
{
    char pad0[12];
    int refs;
    void FUN_009802B0();
};
struct Object;
struct GASValue
{
    char unk0;
    void FUN_00983360();
    void FUN_00984200(Object *);
};
struct State
{
    char pad0[4];
    GASValue *value;
    char pad8[16];
    void *unk18;
    int unk1C;
    char *FUN_00983430(unsigned);
};
struct Object
{
    char pad0[8];
    void(__fastcall **unk8)(Object *, int);
};

struct Result
{
    void FUN_00983980(RefObj **, void *, int);
};
Object *FUN_009A5920(void *, RefObj **);
// Initializes a value and processes the first available entry.
// From src/ThirdParty_Scaleform/0x009A5D40_FUN_009A5D40.cpp
// FUNCTION: 0x009A5D40
void FUN_009A5D40(State *state)
{
    GASValue *value = state->value;
    value->FUN_00983360();
    value->unk0 = 1;
    if (state->unk1C >= 1)
    {
        RefObj *ref;
        ((Result *)state->FUN_00983430(0))->FUN_00983980(&ref, state->unk18, -1);
        Object *obj = FUN_009A5920(state->unk18, &ref);
        if (obj)
        {
            state->value->FUN_00984200(obj);
            obj->unk8[1](obj, 0);
        }
        RefObj *r = ref;
        --r->refs;
        _ReadWriteBarrier();
        if (r->refs == 0)
            r->FUN_009802B0();
    }
}

struct Handle
{
    int unk0;
    void *unk4;
    unsigned unk8;
    bool FUN_009A9C50(const Handle &);
};
struct Value
{
    unsigned next;
    Handle handle;
    int unk10;
};
struct TableData
{
    int count;
    unsigned mask;
    Value entries[1];
};

void __fastcall FUN_009A9CB0(int *);
Value *__fastcall FUN_009A9CE0(Value *, void *, const Value *);
// Removes a matching handle from a chained hash table.
// From src/ThirdParty_Scaleform/0x009AAE40_FUN_009AAE40.cpp
// FUNCTION: 0x009AAE40
void __fastcall FUN_009AAE40(TableData **self, void *, const Handle *key)
{
    TableData *t = *self;
    if (!t)
        return;
    unsigned index = key->unk8 & t->mask;
    unsigned current = index;
    Value *v = &t->entries[current];
    if (v->next == -2 || (v->handle.unk8 & t->mask) != current)
        return;
    volatile unsigned original = current;
    unsigned prev = -1;
    while ((*(volatile unsigned *)&t->mask & v->handle.unk8) != *(unsigned *)&original || !v->handle.FUN_009A9C50(*key))
    {
        prev = current;
        current = v->next;
        if (current == -1)
            return;
        t = *self;
        v = &t->entries[current];
    }
    if (*(unsigned *)&original == current)
    {
        if (v->next != -1)
        {
            Value *next = &(*self)->entries[v->next];
            FUN_009A9CB0((int *)v);
            ((Value * (__thiscall *)(Value *, const Value *)) FUN_009A9CE0)(v, next);
            v = next;
        }
    }
    else
    {
        (*self)->entries[prev].next = v->next;
    }
    FUN_009A9CB0((int *)v);
    --(*self)->count;
}

#include <string.h>
namespace GMemory
{
void *__stdcall Alloc(unsigned);
void __stdcall Free(void *);
} // namespace GMemory
struct SerializedUInt
{
    unsigned value;
    operator unsigned() const
    {
        return value;
    }
};
struct Item
{
    unsigned short a;
    short b;
    SerializedUInt c;
};
struct Array
{
    SerializedUInt size;
    unsigned unk4, unk8;
    Item **blocks;
};
struct ChunkedByteBuffer
{
    unsigned pos, count, capacity;
    unsigned char **pages;
    unsigned grow;
    void FUN_009D79A0(unsigned);
};
void FUN_009D7AA0(Array *, bool(__cdecl *)(Item *, Item *), int);
bool FUN_009D7110(Item *, Item *);
void __fastcall FUN_009D88D0(ChunkedByteBuffer **, SerializedUInt);
int __fastcall FUN_009D8AD0(ChunkedByteBuffer **, SerializedUInt);
__forceinline void Write(ChunkedByteBuffer **self, unsigned char b)
{
    ChunkedByteBuffer *p = *self;
    unsigned page = p->pos >> 12;
    if (page >= p->count)
        p->FUN_009D79A0(page);
    p->pages[page][p->pos & 0xfff] = b;
    ++p->pos;
}
__forceinline void WriteInline(ChunkedByteBuffer **self, unsigned char b)
{
    ChunkedByteBuffer *p = *self;
    unsigned page = p->pos >> 12;
    if (page >= p->count)
    {
        unsigned capacity = p->capacity;
        if (page >= capacity)
        {
            unsigned newCap = p->grow + capacity;
            void **q = (void **)GMemory::Alloc(newCap * sizeof(void *));
            if (p->pages)
            {
                memcpy(q, p->pages, p->count * 4);
                if (p->pages)
                    GMemory::Free(p->pages);
            }
            p->capacity += p->grow;
            p->pages = (unsigned char **)q;
        }
        p->pages[page] = (unsigned char *)GMemory::Alloc(0x1000);
        ++p->count;
    }
    p->pages[page][p->pos & 0xfff] = b;
    ++p->pos;
}
__forceinline void WriteInlinePtr(ChunkedByteBuffer *p, const unsigned char *b)
{
    unsigned page = p->pos >> 12;
    if (page >= p->count)
    {
        unsigned capacity = p->capacity;
        if (page >= capacity)
        {
            unsigned newCap = p->grow + capacity;
            void **q = (void **)GMemory::Alloc(newCap * sizeof(void *));
            if (p->pages)
            {
                memcpy(q, p->pages, p->count * 4);
                if (p->pages)
                    GMemory::Free(p->pages);
            }
            p->capacity += p->grow;
            p->pages = (unsigned char **)q;
        }
        p->pages[page] = (unsigned char *)GMemory::Alloc(0x1000);
        ++p->count;
    }
    p->pages[page][p->pos & 0xfff] = *b;
    ++p->pos;
}
__forceinline void WriteInlineVol(ChunkedByteBuffer **self, unsigned char b)
{
    unsigned char byte = b;
    WriteInlinePtr(*self, &byte);
}
// Serializes two segmented arrays into a chunked byte buffer.
// From src/ThirdParty_Scaleform/0x009DA220_FUN_009DA220.cpp
// FUNCTION: 0x009DA220
void __fastcall FUN_009DA220(char *self)
{
    unsigned i;
    Array *first = (Array *)(self + 0x60);
    for (i = 0; i < first->size; ++i)
    {
        ChunkedByteBuffer **out = (ChunkedByteBuffer **)(self + 0x10);
        Item *item = &first->blocks[i >> 6][i & 63];
        unsigned a = item->a;
        Write(out, (unsigned char)a);
        a >>= 8;
        Write(out, (unsigned char)a);
        int b = item->b;
        Write(out, (unsigned char)b);
        b >>= 8;
        Write(out, (unsigned char)b);
        FUN_009D88D0(out, item->c);
    }
    Array *second = (Array *)(self + 0x74);
    FUN_009D7AA0(second, FUN_009D7110, 0);
    ChunkedByteBuffer **out = (ChunkedByteBuffer **)(self + 0x10);
    FUN_009D8AD0(out, second->size);
    for (i = 0; i < second->size; ++i)
    {
        Item *item = &(*(Item ***)(self + 0x80))[i >> 6][i & 63];
        unsigned a = item->a;
        WriteInline(out, (unsigned char)a);
        a >>= 8;
        WriteInlineVol(out, (unsigned char)a);
        unsigned b = (unsigned short)item->b;
        WriteInline(out, (unsigned char)b);
        b >>= 8;
        WriteInlineVol(out, (unsigned char)b);
        int c = (int)(unsigned)item->c;
        WriteInline(out, (unsigned char)c);
        c >>= 8;
        WriteInlineVol(out, (unsigned char)c);
    }
}

#include <math.h>
struct Point
{
    float x, y, z;
};
struct Triangle
{
    int pad[3];
    unsigned indices[3];
};
extern int DAT_00B555AC[];
class FUN_009F20E0_Class
{
  public:
    char pad[12];
    Point **points;
    void FUN_009F20E0(Point *, Triangle *, int, Point *, int);
};
// Clips a segment against an indexed edge and adjusts its endpoint.
// From src/ThirdParty_Scaleform/0x009F20E0_FUN_009F20E0.cpp
// FUNCTION: 0x009F20E0
void FUN_009F20E0_Class::FUN_009F20E0(Point *a, Triangle *tri, int edge, Point *b, int unused)
{
    unsigned i = tri->indices[DAT_00B555AC[edge]];
    Point *p = &points[i >> 6][i & 63];
    i = tri->indices[DAT_00B555AC[edge + 1]];
    Point *q = &points[i >> 6][i & 63];
    volatile float side = (p->y - b->y) * (q->x - p->x) - (p->x - b->x) * (q->y - p->y);
    if (!(side < -0.1))
    {
        float ax = a->x, ay = a->y;
        volatile float bx = b->x, by = b->y;
        float px = p->x, py = p->y;
        volatile float qx = q->x, qy = q->y;
        double sx = bx - ax, dy = qy - py, sy = by - ay, dx = qx - px;
        float det = dy * sx - dx * sy;
        if (!((float)fabs(det) < (float)(((float)fabs((float)(a->x - b->x)) + (float)fabs((float)(a->y - b->y)) +
                                          (float)fabs((float)(p->x - q->x)) + (float)fabs((float)(p->y - q->y))) *
                                         0.01f)))
        {
            float num = (ay - py) * dx - (ax - px) * dy;
            float t = num / det;
            float x = t * sx + ax, y = t * sy + ay;
            float ny = (a->y - y) * 0.25 + y;
            b->x = x + (a->x - x) * 0.25;
            b->y = ny;
        }
    }
}
