#include <new>
struct Obj {
    int unk0, unk4, unk8, unkC;
    Obj(const Obj& other) { FUN_00A08C90(&other); unkC = other.unkC; }
    ~Obj();
    void FUN_00A08C90(const Obj*);
};
// Constructs a copy in the supplied storage when it is non-null.
// FUNCTION: 0x00A09100
void fun_00a09100(void* storage, const Obj* src) {
    new (storage) Obj(*src);
}


