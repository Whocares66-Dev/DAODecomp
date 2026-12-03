// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <string.h>
#include "GImage.h"

struct FUN_009DC060_Data
{
    unsigned unk0, unk4, unk8;
    union {
        unsigned char unkC;
        struct
        {
            unsigned char kind : 3;
        };
    };
    FUN_009DC060_Data() : unkC(0)
    {
    }
    __forceinline FUN_009DC060_Data &operator=(const FUN_009DC060_Data &s)
    {
        unk0 = s.unk0;
        unk4 = s.unk4;
        unk8 = s.unk8;
        unkC = s.unkC;
        return *this;
    }
    void FUN_009DC060(const FUN_009DC060_Data *src);
};
struct Entry
{
    unsigned unk0, unk4, unk8, start, len, unk14;
    FUN_009DC060_Data data;
    Entry() : unk0(-1), unk4(0), unk8(-1), start(0), len(0), unk14(0)
    {
    }
    __forceinline Entry &operator=(const Entry &s)
    {
        unk0 = s.unk0;
        unk4 = s.unk4;
        unk8 = s.unk8;
        start = s.start;
        len = s.len;
        unk14 = s.unk14;
        data = s.data;
        return *this;
    }
};
struct List
{
    Entry *entries;
    unsigned count;
};
struct Context
{
    List *list;
    unsigned pos;
    int unk8;
    Entry result;
    unsigned mask;
    void FUN_009DC0B0();
};
// Selects the next matching range and combines its data with overlapping
// ranges.

struct Stub9DBE60
{
    int unk0;
    unsigned unk4;
    unsigned unk8;
    bool Check() const;
    void FUN_009DC2F0();
    void FUN_009DC3F0(unsigned amount);
};
__declspec(noinline) bool Stub9DBE60::Check() const
{
    return unk4 >= unk8;
}
// Advances the offset if the stream is not at its limit.

struct Receiver
{
    void FUN_009DC410(void *a, void *b, void *c);
    Receiver *FUN_009DC4C0(Receiver *p, void *a, void *b);
};

struct Element
{
    int a, b, c, d, e, f, g, h, i;
    char j;
};
struct Array
{
    Element *data;
    unsigned size;
    void FUN_00991A30(unsigned);
    void FUN_009DC4E0(unsigned, const Element &);
};
// Inserts an element into the array, shifting subsequent elements.

class ScaleformObject
{
  public:
    char pad[0x2a];
    short state;
    void FUN_0095E830(int value);
    int FUN_009DC8F0(int value);
};

class GFxGlyphRasterCache
{
  public:
    int pad0[0xb5];
    GImage *image;
    void FUN_009DCFD0(GImage *, int, int, unsigned, unsigned);
};
// Copies a rectangle of image rows into a reusable image buffer.

struct Node
{
    int pad[0x13d8 / 4];
    Node *next;
};
struct Buffer
{
    Node *head;
    int unk4;
    int unk8;
    int unkC;
};
void __stdcall Free(void *ptr);

// Frees the linked nodes, then resets the buffer.

struct FUN_009DD290
{
    int unk0, unk4, unk8, unkC, unk10;
    FUN_009DD290 &operator=(const FUN_009DD290 &other);
};

class GFx_PagedPairArray
{
  public:
    struct Page
    {
        unsigned unk0;
        unsigned mask;
    };

    struct Key
    {
        unsigned unk0;
        unsigned short unk4;
        unsigned char unk6, unk7, unk8, unk9, unkA;
        signed char unkB;
    };

    Page *page;
    int FUN_009DECC0(const Key *key);
    int FUN_009DD520(const Key *key, unsigned bucket);
};

// Looks up a key in its hash bucket and returns -1 if the table is unallocated.

// From src/ThirdParty_Scaleform/0x009DC4C0_FUN_009DC4C0.cpp
// FUNCTION: 0x009DC4C0
Receiver *Receiver::FUN_009DC4C0(Receiver *p, void *a, void *b)
{
    p->FUN_009DC410(this, a, b);
    return p;
}

// From src/ThirdParty_Scaleform/0x009DC4E0_FUN_009DC4E0.cpp
// FUNCTION: 0x009DC4E0
void Array::FUN_009DC4E0(unsigned index, const Element &value)
{
    FUN_00991A30(size + 1);
    if (index < size - 1)
        memmove(data + index + 1, data + index, (size - index - 1) * sizeof(Element));
    Element *p = data + index;
    if (p)
    {
        p->a = value.a;
        p->b = value.b;
        p->c = value.c;
        p->d = value.d;
        p->e = value.e;
        p->f = value.f;
        p->g = value.g;
        p->h = value.h;
        p->i = value.i;
        p->j = value.j;
    }
}
