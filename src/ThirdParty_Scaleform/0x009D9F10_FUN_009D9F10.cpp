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
