#include <math.h>
#include <intrin.h>
#include <string.h>

struct Point
{
    float x, y;
};
struct Path
{
    unsigned unk0, count, start;
    char pad[12];
};
typedef struct
{
    char pad0[0x14];
    Point **points;
    char pad18[4];
    unsigned count;
    char pad20[8];
    Path **paths;
    void FUN_009D59B0(float tolerance);
} Unnamed;
// Replaces adjacent points that lie within the supplied distance.

// Widens the four running extremes (min x, min y, max x, max y) over a run of
// 2D points: `count` points from index `start` in a table of 256-point pages,
// 8 bytes (two floats) per point.
struct PointPageTable
{
    char unk0[0x14];
    char **pages;
};
struct PointRun
{
    PointPageTable *table;
    unsigned count;
    unsigned start;
};

struct Resource;
struct ResourceOps
{
    void(__fastcall *add)(Resource *);
    void(__fastcall *release)(Resource *, int);
};
struct Resource
{
    int unk0, unk4;
    ResourceOps *unk8;
};
struct Loader
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void load(Resource **, const int *, int);
};
extern int DAT_00B550C4;
struct Matrix
{
    float v[6];
};
struct Context
{
    Resource *a;
    int unk4;
    Resource *b;
    Resource *c;
    Resource *d;
    Resource *e;
    Resource *f;
    int unk1C;
    float unk20;
    Matrix matrix;
    int unk3C, unk40, unk44;
    void FUN_009D68A0(Loader *, Resource *, int, float, const Matrix *);
};
// Loads resources and initializes the associated state.

struct GMatrix2D
{
    void SetIdentity();
};
struct ScaleformThing
{
    int unk00, unk04, unk08, unk0C, unk10, unk14, unk18, unk1C, unk20;
    GMatrix2D matrix;
    void FUN_009D68A0(int, int, int, float, int);
    ScaleformThing *FUN_009D6A60(int a, int b, int c, float d, int e);
};
// Forwards initialization values after clearing state and setting its matrix
// identity.

struct Entry
{
    unsigned short pad;
    unsigned short value;
    int tail;
};
struct FUN_009D78C0
{
    int pad0[24];
    unsigned size;
    int pad64[2];
    Entry **chunks;
    void Set(unsigned index, unsigned short value);
};

struct Elem
{
    int flag;
    int pad[4];
};
struct Data
{
    int unk0;
    int count;
    Elem elems[1];
};
struct Holder
{
    Data *data;
};
namespace GMemory
{
void __stdcall Free(void *ptr);
}

// Marks every element invalid, frees the array and clears the pointer.

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
void __stdcall Free(void *ptr);
} // namespace GMemory

struct PageTable
{
    int unk0;
    int count;
    unsigned int capacity;
    void **pages;
    int growBy;
    void FUN_009D7930(unsigned int index);
};

// Allocates a 0x200-byte page at the requested slot, growing the page table if
// needed.

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
void __stdcall Free(void *ptr);
} // namespace GMemory
struct ChunkedByteBuffer
{
    int unk0;
    int unk4;
    unsigned int unk8;
    void **unkC;
    int unk10;
    void FUN_009D79A0(unsigned int index);
};
// Allocates a 0x1000-byte page at the requested index, growing the pointer
// table if needed.

struct Item
{
    unsigned short a, b;
    unsigned c;
};
struct Array
{
    int size;
    int unk4, unk8;
    Item **blocks;
};
__forceinline Item &at(Array *a, unsigned i)
{
    return a->blocks[i >> 6][i & 63];
}
__forceinline void swap(Item &a, Item &b)
{
    Item t = a;
    a = b;
    b = t;
}
// Sorts the segmented array using the supplied comparison function.

// From src/ThirdParty_Scaleform/0x009D59B0_FUN_009D59B0.cpp
// FUNCTION: 0x009D59B0
void Unnamed::FUN_009D59B0(float tolerance)
{
    for (unsigned i = 0; i < count; ++i)
    {
        Path &path = paths[i >> 6][i & 63];
        if (path.count > 2)
        {
            unsigned start = path.start;
            unsigned end = path.count - 1;
            Point prev = points[start >> 8][start & 255];
            for (unsigned j = 1; j < end; ++j)
            {
                unsigned index = start + j;
                Point &p = points[index >> 8][index & 255];
                if (fabsf(p.x - prev.x) + fabsf(p.y - prev.y) >= tolerance)
                    prev = p;
                else
                    p = prev;
            }
            unsigned index = start + end;
            prev = points[index >> 8][index & 255];
            index = start + end - 1;
            Point &p = points[index >> 8][index & 255];
            if (fabsf(p.x - prev.x) + fabsf(p.y - prev.y) < tolerance)
                p = prev;
        }
    }
}

// From src/ThirdParty_Scaleform/0x009D5D20_FUN_009D5D20.cpp
// FUNCTION: 0x009D5D20
void FUN_009D5D20(PointRun *run, float *minX, float *minY, float *maxX, float *maxY)
{
    for (unsigned i = 0; i < run->count; ++i)
    {
        unsigned idx = run->start + i;
        char *page = run->table->pages[idx >> 8];
        float *pt = (float *)(page + (idx & 0xff) * 8);
        if (pt[0] < *minX)
        {
            *minX = pt[0];
        }
        if (pt[1] < *minY)
        {
            *minY = pt[1];
        }
        if (pt[0] > *maxX)
        {
            *maxX = pt[0];
        }
        if (pt[1] > *maxY)
        {
            *maxY = pt[1];
        }
    }
}

// From src/ThirdParty_Scaleform/0x009D68A0_FUN_009D68A0.cpp
// FUNCTION: 0x009D68A0
void Context::FUN_009D68A0(Loader *loader, Resource *r, int x, float y, const Matrix *m)
{
    Resource *p[5] = {0, 0, 0, 0, 0};
    loader->load(p, &DAT_00B550C4, 5);
    Resource *q = p[0];
    if (a)
        a->unk8->release(a, 0);
    a = q;
    _ReadWriteBarrier();
    q = p[1];
    if (b)
        b->unk8->release(b, 0);
    b = q;
    _ReadWriteBarrier();
    q = p[2];
    if (c)
        c->unk8->release(c, 0);
    c = q;
    _ReadWriteBarrier();
    q = p[3];
    if (d)
        d->unk8->release(d, 0);
    d = q;
    _ReadWriteBarrier();
    q = p[4];
    if (e)
        e->unk8->release(e, 0);
    e = q;
    if (r)
        r->unk8->add(r);
    if (f)
        f->unk8->release(f, 0);
    f = r;
    (volatile float &)unk20 = y;
    unk4 = 0;
    unk3C = 0;
    unk44 = 0;
    unk40 = 0;
    unk1C = x;
    matrix.v[0] = m->v[0];
    matrix.v[1] = m->v[1];
    matrix.v[2] = m->v[2];
    matrix.v[3] = m->v[3];
    matrix.v[4] = m->v[4];
    matrix.v[5] = m->v[5];
}

// From src/ThirdParty_Scaleform/0x009D6A60_FUN_009D6A60.cpp
// FUNCTION: 0x009D6A60
ScaleformThing *ScaleformThing::FUN_009D6A60(int a, int b, int c, float d, int e)
{
    unk00 = 0;
    unk08 = 0;
    unk0C = 0;
    unk10 = 0;
    unk14 = 0;
    int *matrixBase = (int *)&matrix;
    *(matrixBase - 3) = 0;
    matrix.SetIdentity();
    FUN_009D68A0(a, b, c, d, e);
    return this;
}

// From src/ThirdParty_Scaleform/0x009D78C0_FUN_009D78C0.cpp
// FUNCTION: 0x009D78C0
void FUN_009D78C0::Set(unsigned index, unsigned short value)
{
    if (index < size)
        chunks[index >> 6][index & 0x3f].value = value;
}

// From src/ThirdParty_Scaleform/0x009D78F0_FUN_009D78F0.cpp
// FUNCTION: 0x009D78F0
void __fastcall FUN_009D78F0(Holder *h)
{
    if (h->data)
    {
        unsigned c = h->data->count;
        for (unsigned i = 0; i <= c; i++)
        {
            if (h->data->elems[i].flag != -2)
                h->data->elems[i].flag = -2;
        }
        GMemory::Free(h->data);
        h->data = 0;
    }
}

// From src/ThirdParty_Scaleform/0x009D7930_FUN_009D7930.cpp
// FUNCTION: 0x009D7930
void PageTable::FUN_009D7930(unsigned int index)
{
    if (index >= capacity)
    {
        unsigned int newCap = growBy + capacity;
        void **newPages = (void **)GMemory::Alloc(newCap * sizeof(void *));
        if (pages)
        {
            memcpy(newPages, pages, count * 4);
            if (pages)
                GMemory::Free(pages);
        }
        capacity += growBy;
        pages = newPages;
    }
    pages[index] = GMemory::Alloc(0x200);
    count++;
}

// From src/ThirdParty_Scaleform/0x009D79A0_FUN_009D79A0.cpp
// FUNCTION: 0x009D79A0
void ChunkedByteBuffer::FUN_009D79A0(unsigned int index)
{
    if (index >= unk8)
    {
        unsigned int newCap = unk10 + unk8;
        void **newPages = (void **)GMemory::Alloc(newCap * sizeof(void *));
        if (unkC)
        {
            memcpy(newPages, unkC, unk4 * 4);
            if (unkC)
                GMemory::Free(unkC);
        }
        unk8 += unk10;
        unkC = newPages;
    }
    unkC[index] = GMemory::Alloc(0x1000);
    unk4++;
}

// From src/ThirdParty_Scaleform/0x009D7AA0_FUN_009D7AA0.cpp
// FUNCTION: 0x009D7AA0
void FUN_009D7AA0(Array *a, bool(__cdecl *less)(Item *, Item *), int end)
{
    if (!end)
        end = a->size;
    if ((int)end < 2)
        return;
    int stack[80];
    int *top = stack;
    int start = 0;
    int i, j;
sort_range:
    if ((int)(end - start) > 9)
    {
        int mid = (int)(end - start) / 2 + start;
        swap(at(a, start), at(a, mid));
        i = start + 1;
        j = end - 1;
        if (less(&at(a, j), &at(a, i)))
        {
            swap(at(a, j), at(a, i));
        }
        if (less(&at(a, start), &at(a, i)))
        {
            swap(at(a, start), at(a, i));
        }
        if (less(&at(a, j), &at(a, start)))
        {
            swap(at(a, j), at(a, start));
        }
        for (;;)
        {
            do
            {
                ++i;
            } while (less(&at(a, i), &at(a, start)));
            do
            {
                --j;
            } while (less(&at(a, start), &at(a, j)));
            if (i > j)
                break;
            swap(at(a, i), at(a, j));
        }
        swap(at(a, start), at(a, j));
        if ((int)(j - start) > (int)(end - i))
        {
            top[0] = start;
            top[1] = j;
            start = i;
        }
        else
        {
            top[0] = i;
            top[1] = end;
            end = j;
        }
        top += 2;
        goto sort_range;
    }
    j = start;
    for (i = start + 1; (int)i < (int)end; ++i)
    {
        while (less(&at(a, j + 1), &at(a, j)))
        {
            swap(at(a, j + 1), at(a, j));
            if (j == start)
                break;
            --j;
        }
        j = i;
    }
    if (top <= stack)
        return;
    top -= 2;
    start = top[0];
    end = top[1];
    goto sort_range;
}
