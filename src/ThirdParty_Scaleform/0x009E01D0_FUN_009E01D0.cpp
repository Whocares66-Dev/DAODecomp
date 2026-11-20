// Candidate for 0x009E01D0 FUN_009E01D0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Entry { int a, b, c; unsigned int value; int d; };   // 0x14 bytes, value at +0xc

struct Table {
    Entry *base;                                  // +0
    int FUN_009DECC0(unsigned int *key);
};

class Owner {
public:
    unsigned int FUN_009E01D0(unsigned int *key);
    char pad[0x7c];
    Table table;                                  // +0x7c
};

// FUNCTION: 0x009E01D0
unsigned int Owner::FUN_009E01D0(unsigned int *key)
{
    int idx = table.FUN_009DECC0(key);
    if (idx >= 0) {
        Entry *e = (Entry *)((char *)table.base + 0xc) + idx;
        if (e != 0) {
            unsigned int *pv = &e->value;
            if (pv != 0) {
                return *pv;
            }
        }
    }
    return 0;
}
