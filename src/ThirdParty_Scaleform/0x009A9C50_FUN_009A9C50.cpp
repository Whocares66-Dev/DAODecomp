#include <windows.h>

struct RefCounted { int unk0; int unk4; volatile LONG refCount; };

struct Handle {
    int unk0;
    RefCounted* obj;
    int unk8;
    Handle(const Handle& o) : unk0(o.unk0), obj(o.obj) {
        InterlockedExchangeAdd(&obj->refCount, 1);
        unk8 = o.unk8;
    }
    void FUN_009A9C50(const Handle& other);
};

void FUN_009A9B10(Handle a, Handle b);

// Calls FUN_009A9B10 with by-value (ref-counted) copies of this and other.
// FUNCTION: 0x009A9C50
void Handle::FUN_009A9C50(const Handle& other) {
    FUN_009A9B10(*this, other);
}
