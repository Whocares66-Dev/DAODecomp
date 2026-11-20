#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct GASSuperObject {
    char pad0[0x20];
    struct {
        char pad0[0x10];
        struct {
            void (__thiscall *slots[9])(void*);
        } *vtable;
    } *unk20;
    void FUN_00939D30();
};

// Dispatches through the object referenced at offset 0x20.
// FUNCTION: 0x00939D30
void GASSuperObject::FUN_00939D30() {
    void* __restrict p = &unk20->vtable; void (__thiscall ** __restrict v)(void*) = *(void (__thiscall ***)(void*))p; _ReadWriteBarrier(); v[8](p);
}


