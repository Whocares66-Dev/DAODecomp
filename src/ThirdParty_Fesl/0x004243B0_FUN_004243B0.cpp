#include <stdlib.h>
extern "C" int printf(const char*, ...);
struct FeslAllocator {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* Alloc(int size, int flags);
};
extern FeslAllocator* DAT_00C1D9E0;
struct FeslObjBase {
    virtual void f0();
    int unk04, unk08;
    FeslObjBase() : unk04(0), unk08(0) {}
};
struct FeslObj : FeslObjBase { virtual void f0(); };
struct FeslContext {
    void FUN_0041F4A0(FeslObj*);
    void FUN_004243B0();
};
static __forceinline void* FeslAlloc(int n) {
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0) return DAT_00C1D9E0->Alloc(n, 0);
    return malloc(n);
}
inline void* operator new(size_t, void* p) { return p; }
// Allocates and initializes an object before passing it to the receiving object.
// FUNCTION: 0x004243B0
void FeslContext::FUN_004243B0() {
    void* mem = FeslAlloc(12);
    FUN_0041F4A0(mem ? new (mem) FeslObj : 0);
}
