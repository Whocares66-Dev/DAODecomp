// Candidate for 0x0098AEE0 FUN_0098AEE0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Aee0Owner
{
    char pad[0x18];
    int nextId;
};

struct Aee0Item
{
    int f[8];
    int id;
    unsigned short w;

    Aee0Item(Aee0Owner *o);
};

// FUNCTION: 0x0098AEE0
Aee0Item::Aee0Item(Aee0Owner *o)
{
    f[0] = 0;
    f[1] = 0;
    f[2] = 0;
    f[3] = 0;
    f[4] = 0;
    f[5] = 0;
    f[6] = 0;
    f[7] = 0;
    w = 0;
    int v = o->nextId;
    o->nextId = v + 1;
    id = v;
}
