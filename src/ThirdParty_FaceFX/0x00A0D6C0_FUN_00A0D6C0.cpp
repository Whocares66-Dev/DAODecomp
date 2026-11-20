#include <new>

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
} }

struct FxElem54 {
    char data[0x54];
    FxElem54(const FxElem54& other);
};

struct FxArrayBase54 {
    FxElem54* items;
    unsigned int capacity;
    unsigned int count;
    FxArrayBase54(unsigned int n)
    {
        FxElem54* mem;
        if (n == 0)
            mem = 0;
        else
            mem = (FxElem54*)OC3Ent::Face::FxAlloc(n * sizeof(FxElem54));
        items = mem;
        capacity = n;
        count = 0;
    }
    unsigned int Size() const { return count; }
    ~FxArrayBase54();
};

// Copy constructor of an array of 0x54-byte elements (FaceFX FxArray): allocates and copy-constructs each.
struct FxArray54 : FxArrayBase54 {
    FxArray54(const FxArray54& other);
};

// FUNCTION: 0x00A0D6C0
FxArray54::FxArray54(const FxArray54& other) : FxArrayBase54(other.count)
{
    for (; count < other.count; count++) {
        const FxElem54* src = other.items + count;
        FxElem54* slot = items + count;
        new (slot) FxElem54(*src);
    }
}
