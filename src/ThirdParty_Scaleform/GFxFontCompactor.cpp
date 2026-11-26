#include "GFxFontCompactor.h"

union Key {
    unsigned int u;
    struct {
        short x;
        short y;
    } s;
};

struct PageTable {
    unsigned int size;
    unsigned int capacity;
    int unk8;
    unsigned int** pages;

    void FUN_009F1100(unsigned int index);

    __forceinline void Push(unsigned int v)
    {
        unsigned int idx = size >> 6;
        if (idx >= capacity)
            FUN_009F1100(idx);
        pages[idx][size & 0x3f] = v;
        size++;
    }
    __forceinline unsigned int Back()
    {
        unsigned int k = size - 1;
        return pages[k >> 6][k & 0x3f];
    }
};

struct Entry {
    int unk0;
    int refs;
};

struct EntryTable {
    char pad0[0x20];
    PageTable keys;
    unsigned int pad30;
    unsigned int count;
    int pad38;
    int pad3c;
    Entry** entries;

    unsigned int FUN_009D9F10(short a, short b);
};

// Pushes the (a,b) key unless it is already on top of the stack, and bumps the top entry's refcount.

// From src/ThirdParty_Scaleform/0x009D8730_FUN_009D8730.cpp

// FUNCTION: 0x009D8730
GFxFontCompactor::GFxFontCompactor(unsigned int value) {
    unk10.SetDword_0x0(value);
    unk14.SetDword_0x0(value);
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 64;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    unk44 = 64;
    unk48 = 0;
    unk4C = 0;
    unk50 = 0;
    unk54 = 0;
    unk58 = 64;
    unk5C = 0;
    unk60 = 0;
    unk64 = 0;
    unk68 = 0;
    unk6C = 0;
    unk70 = 64;
    unk74 = 0;
    unk78 = 0;
    unk7C = 0;
    unk80 = 0;
    unk84 = 64;
}

// From src/ThirdParty_Scaleform/0x009D9F10_FUN_009D9F10.cpp
// FUNCTION: 0x009D9F10
unsigned int EntryTable::FUN_009D9F10(short a, short b)
{
    Key v;
    unsigned int n = count - 1;
    if (entries[n >> 6][n & 0x3f].refs != 0) {
        v.u = keys.Back();
        if (a == (v.s.x >> 1) && b == v.s.y)
            return v.u >> 16;
    }
    v.s.x = a * 2;
    v.s.y = b;
    keys.Push(v.u);
    unsigned int m = count - 1;
    int* p = &entries[m >> 6][m & 0x3f].refs;
    ++*p;
    return (unsigned int)p;
}
