#include <string.h>

typedef void(__thiscall *Callback)(void *, int, int, int, int);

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
    void FUN_009E2760(unsigned int index);
};
// Allocates a 0x80-byte page at the given index, growing the pointer table if
// needed.

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
void __stdcall Free(void *ptr);
} // namespace GMemory
struct Storage
{
    int unk0;
    int unk4;
    unsigned int unk8;
    void **unkC;
    int unk10;
    void FUN_009E27D0(unsigned int index);
};
// Allocates a 0x1c00-byte block at an index, growing the pointer table if
// needed.

struct Element
{
    int a, b, c;
};
struct Array
{
    unsigned size;
    int unk4, unk8;
    Element **pages;
    __forceinline Element &At(unsigned i)
    {
        return pages[i >> 8][i & 255];
    }
};
struct Range
{
    int start, end;
};
static __forceinline Element &At(Array *a, unsigned i)
{
    return a->At(i);
}
static __forceinline void Swap(Element &a, Element &b)
{
    Element t = a;
    a = b;
    b = t;
}
// Sorts a paged array using the supplied comparator.

struct ScaleformInitData
{
    volatile unsigned f0, f1;
    unsigned pad[3];
    volatile unsigned f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18, f19, f20, f21, f22, f23, f24,
        f25, f26, f27, f28, f29;
    ScaleformInitData();
};

struct Entry
{
    unsigned a, b, c, d;
    int e;
    unsigned f, g;
};
struct Out
{
    unsigned a, b;
    int c;
};
class Unnamed
{
  public:
    unsigned count, capacity, unk8;
    Out **pages;
    void FUN_00979670(unsigned index);
};
// Copies live entries into the compact array.

struct Point
{
    unsigned x, y, flags;
};
struct S
{
    void FUN_009E2E10(unsigned index, const Point *point);
    void FUN_009E2FD0(unsigned a, unsigned b);
};
// Recursively processes dependent entries in a Scaleform tree.

namespace GMemory
{
void __stdcall Free(void *ptr);
}

struct Inner
{
    int pad[4];
    int value;
};
struct Outer
{
    int pad;
    Inner *inner;
};

// From src/ThirdParty_Scaleform/0x009E2740_FUN_009E2740.cpp
// FUNCTION: 0x009E2740
bool FUN_009E2740(unsigned *param_1, unsigned *param_2)
{
    if (param_2[1] == param_1[1])
        return param_2[0] < param_1[0];
    return param_2[1] < param_1[1];
}

// From src/ThirdParty_Scaleform/0x009E2760_FUN_009E2760.cpp
// FUNCTION: 0x009E2760
void PageTable::FUN_009E2760(unsigned int index)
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
    pages[index] = GMemory::Alloc(0x80);
    count++;
}

// From src/ThirdParty_Scaleform/0x009E27D0_FUN_009E27D0.cpp
// FUNCTION: 0x009E27D0
void Storage::FUN_009E27D0(unsigned int index)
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
    unkC[index] = GMemory::Alloc(0x1c00);
    unk4++;
}

// From src/ThirdParty_Scaleform/0x009E2840_FUN_009E2840.cpp
// FUNCTION: 0x009E2840
void FUN_009E2840(Array *a, bool(__cdecl *less)(const Element *, const Element *), int end)
{
    if (!end)
        end = a->size;
    if (end < 2)
        return;
    Range stack[40];
    Range *top = stack;
    int start = 0;
    for (;;)
    {
        int i = start;
        if (end - i > 9)
        {
            int mid = (end - i) / 2 + i;
            Swap(At(a, i), At(a, mid));
            ++i;
            int hi = end - 1;
            if (less(&At(a, hi), &At(a, i)))
                Swap(At(a, hi), At(a, i));
            if (less(&At(a, start), &At(a, i)))
                Swap(At(a, start), At(a, i));
            if (less(&At(a, hi), &At(a, start)))
                Swap(At(a, hi), At(a, start));
            for (;;)
            {
                do
                {
                    ++i;
                } while (less(&At(a, i), &At(a, start)));
                do
                {
                    --hi;
                } while (less(&At(a, start), &At(a, hi)));
                if (i > hi)
                    break;
                Swap(At(a, i), At(a, hi));
            }
            Swap(At(a, start), At(a, hi));
            if (hi - start > end - i)
            {
                top->start = start;
                top->end = hi;
                start = i;
            }
            else
            {
                top->start = i;
                top->end = end;
                end = hi;
            }
            ++top;
            continue;
        }
        int j = start;
        for (++i; i < end; j = i, ++i)
        {
            while (less(&At(a, j + 1), &At(a, j)))
            {
                Swap(At(a, j + 1), At(a, j));
                if (j == start)
                    break;
                --j;
            }
        }
        if (top <= stack)
            break;
        --top;
        start = top->start;
        end = top->end;
    }
}

// From src/ThirdParty_Scaleform/0x009E2DA0_FUN_009E2DA0.cpp
// FUNCTION: 0x009E2DA0
ScaleformInitData::ScaleformInitData() : f0(0x400), f1(0x400)
{
    f5 = 0;
    f6 = 0;
    f7 = 0;
    f8 = 0;
    f9 = 0x100;
    f10 = 0;
    f11 = 0;
    f12 = 0;
    f13 = 0;
    f14 = 0x100;
    f15 = 0;
    f16 = 0;
    f17 = 0;
    f18 = 0;
    f19 = 0x10;
    f20 = 0;
    f21 = 0;
    f22 = 0;
    f23 = 0;
    f24 = 0x100;
    f25 = 0;
    f26 = 0;
    f27 = 0;
    f28 = 0;
    f29 = 0x40;
}

// From src/ThirdParty_Scaleform/0x009E2F20_FUN_009E2F20.cpp
// FUNCTION: 0x009E2F20
void __fastcall FUN_009E2F20(char *self)
{
    unsigned i = 0;
    if (i < *(unsigned *)(self + 0x50))
        do
        {
            Entry *e = (*(Entry ***)(self + 0x5c))[i >> 8] + (i & 255);
            if (e->e != -1)
            {
                Out value = {e->a, e->b, e->e};
                Unnamed *out = (Unnamed *)(self + 0x28);
                unsigned page = out->count >> 8;
                if (page >= out->capacity)
                    out->FUN_00979670(page);
                out->pages[page][out->count & 255] = value;
                ++out->count;
            }
            ++i;
        } while (i < *(unsigned *)(self + 0x50));
}

// From src/ThirdParty_Scaleform/0x009E2FD0_FUN_009E2FD0.cpp
// FUNCTION: 0x009E2FD0
void S::FUN_009E2FD0(unsigned a, unsigned b)
{
    unsigned *node = (unsigned *)(*(int *)((char *)this + 0x5c) + (a >> 8) * 4);
    node = (unsigned *)(*node + (a & 0xff) * 0x1c);
    while (node[2] >= *(unsigned *)((char *)this + 0xc))
    {
        if (node[3] < *(unsigned *)((char *)this + 0x10))
            return;
        unsigned *p;
        while (true)
        {
            if (b >= *(unsigned *)((char *)this + 0x14))
                return;
            int base = *(int *)((char *)this + 0x20);
            p = (unsigned *)(*(int *)(base + (b >> 8) * 4) + (b & 0xff) * 0xc);
            if ((p[2] & 0x80000000) == 0 && p[0] <= node[2] && p[1] <= node[3])
                break;
            ++b;
        }
        FUN_009E2E10(a, (const Point *)p);
        p[2] |= 0x80000000;
        ++*(unsigned *)((char *)this + 8);
        FUN_009E2FD0(node[5], b);
        a = node[6];
        node = (unsigned *)(*(int *)((char *)this + 0x5c) + (a >> 8) * 4);
        node = (unsigned *)(*node + (a & 0xff) * 0x1c);
    }
}

// From src/ThirdParty_Scaleform/0x009E37A0_FUN_009E37A0.cpp
// FUNCTION: 0x009E37A0
int FUN_009E37A0(Outer *param_1)
{
    Inner *p = param_1->inner;
    if (p != 0)
        return p->value;
    return 0;
}
