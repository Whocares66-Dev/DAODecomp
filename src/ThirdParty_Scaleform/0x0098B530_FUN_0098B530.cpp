// Candidate for 0x0098B530 FUN_0098B530. Check: python tools/daocheck.py <this file>
// Creates an Aee0Item owned by this Aee0Owner: new Aee0Item(this).

struct GMemory
{
    static void * __stdcall Alloc(unsigned int size);
};

struct Aee0Owner;

struct Aee0Item
{
    int f[8];
    int id;
    unsigned short w;

    Aee0Item(Aee0Owner *o) throw();
    static void * operator new(unsigned int size) { return GMemory::Alloc(size); }
};

struct Aee0Owner
{
    char pad[0x18];
    int nextId;

    Aee0Item * CreateItem();
};

// FUNCTION: 0x0098B530
Aee0Item * Aee0Owner::CreateItem()
{
    return new Aee0Item(this);
}
