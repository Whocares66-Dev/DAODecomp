#include <algorithm>
#include "ResourceHandle.h"

struct Ref;
struct RefVtable { void (__fastcall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int pad[2]; RefVtable* vtable; };

struct Elem20 {
    Ref* ref;
    int unk4;
    ResourceHandle handle;
    char unk10;
    char pad[3];
    Elem20& operator=(const Elem20& other) {
        if (other.ref) other.ref->vtable->add(other.ref);
        if (ref) ref->vtable->release(ref, 0);
        ref = other.ref;
        unk4 = other.unk4;
        handle = other.handle;
        unk10 = other.unk10;
        return *this;
    }
};

// FUNCTION: 0x0052AAC0 std::_Fill
template void std::_Fill(Elem20*, Elem20*, const Elem20&);
