#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct GASSuperObject {
    char pad0[0x20];
    struct {
        char pad0[0x10];
        struct {
            void (__thiscall *slots[10])(void*);
        } *vtable;
    } *unk20;
    void FUN_00939D40();
};

// Forwards virtual slot 0x24 through the referenced object's interface at +0x10.
// FUNCTION: 0x00939D40
void GASSuperObject::FUN_00939D40() {
    void* __restrict p = &unk20->vtable;
    void (__thiscall ** __restrict v)(void*) = *(void (__thiscall ***)(void*))p;
    _ReadWriteBarrier();
    v[9](p);
}
