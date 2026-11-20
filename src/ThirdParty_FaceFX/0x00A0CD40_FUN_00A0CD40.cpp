#include <new>
namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }

struct FaceFXRefCount { int unk0; int count; };
struct FaceFXRefObject { FaceFXRefCount* refCount; };
struct FaceFXRefPtr {
    FaceFXRefObject* ptr;
    FaceFXRefPtr(const FaceFXRefPtr& other);
};

struct FaceFXRefEntry {
    FaceFXRefPtr ref;
    float value;
};

struct FaceFXArrayBase { ~FaceFXArrayBase(); };
struct FaceFXRefArray {
    FaceFXRefEntry* data;
    unsigned int capacity;
    unsigned int size;
    FaceFXArrayBase tail;
    FaceFXRefArray(const FaceFXRefArray& other);
    unsigned int AllocEntries(unsigned int n)
    {
        FaceFXRefEntry* p;
        if (n == 0)
            p = 0;
        else
            p = (FaceFXRefEntry*)OC3Ent::Face::FxAlloc(n * 8);
        data = p;
        return n;
    }
};

// Copy constructor of an array of (reference-counted pointer, float) pairs.
// FUNCTION: 0x00A0CD40
FaceFXRefArray::FaceFXRefArray(const FaceFXRefArray& other)
    : capacity(AllocEntries(other.size)), size(0)
{
    for (; size < other.size; )
    {
        const FaceFXRefEntry* s = other.data + size;
        FaceFXRefEntry* d = data + size;
        new (d) FaceFXRefEntry(*s);
        ++size;
    }
}
