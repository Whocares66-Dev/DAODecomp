extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <windows.h>
struct Ref
{
    unsigned unk0;
    int unk4;
    volatile LONG unk8;
    unsigned char text[1];
};
struct RCPtr
{
    Ref *p;
    void Assign(const RCPtr &);
};
struct Value
{
    RCPtr ref;
    int unk4;
    int unk8;
};
struct FUN_009BB110_Context
{
    int unk0;
    Value value;
    FUN_009BB110_Context *FUN_009BB110(const FUN_009BB110_Context *);
};
struct TableData
{
    unsigned unk0, unk4;
    FUN_009BB110_Context entries[1];
};

unsigned __stdcall FUN_0090F100(const unsigned char *, unsigned, unsigned);
struct Table
{
    TableData *unk0;
    void FUN_009BB290(unsigned);
    void FUN_009BB700(Value *, unsigned);
};
struct HashInput
{
    const unsigned char *text;
    unsigned length;
};
__forceinline HashInput GetInput(Ref *r)
{
    HashInput result;
    result.length = r->unk0 & 0x7fffffff;
    result.text = r->text;
    return result;
}
struct IndexInput
{
    unsigned hash;
    const unsigned *mask;
};
__forceinline unsigned GetIndex(IndexInput i)
{
    return i.hash & *i.mask;
}

struct Entry
{
    unsigned int index, count;
};
struct Pair
{
    unsigned short a, b;
};
struct PageTable
{
    unsigned int size, count, capacity;
    void **pages;
    unsigned int growBy;
    void FUN_009D7930(unsigned int);
    void FUN_009F1100(unsigned int);
};
void __fastcall FUN_009D9AC0(void *);
__forceinline void appendRange(PageTable *p, const Entry &e)
{
    unsigned int page = p->size >> 6;
    if (page >= p->count)
        p->FUN_009D7930(page);

    ((Entry *)p->pages[page])[p->size & 63] = e;
    ++p->size;
}
__forceinline void appendPair(PageTable *p, Pair value)
{
    unsigned int page = p->size >> 6;
    if (page >= p->count)
        p->FUN_009F1100(page);
    ((Pair *)p->pages[page])[p->size & 63] = value;
    ++p->size;
}
// Appends a range and a pair of packed 16-bit values.
// From src/ThirdParty_Scaleform/0x009D9E80_FUN_009D9E80.cpp
// FUNCTION: 0x009D9E80
void __fastcall FUN_009D9E80(void *self, void *, unsigned short a, unsigned short b)
{
    PageTable *ranges = (PageTable *)((char *)self + 0x34);
    if (ranges->size)
        FUN_009D9AC0(self);
    PageTable *values = (PageTable *)((char *)self + 0x20);
    Entry e = {values->size, 1};
    appendRange(ranges, e);
    Pair v = {(unsigned short)(a * 2), b};
    appendPair(values, v);
}
