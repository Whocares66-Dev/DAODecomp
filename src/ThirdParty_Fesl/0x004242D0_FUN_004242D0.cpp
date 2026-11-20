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
    int a, b;
    FeslObjBase() : a(0), b(0) {}
};
struct FeslObj : FeslObjBase {
    virtual void f0();
};
struct Holder {
    void FUN_0041F530(FeslObj* o);
    void FUN_004242D0();
};
static __forceinline void* FeslAlloc(int n)
{
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0) return DAT_00C1D9E0->Alloc(n, 0);
    return malloc(n);
}
inline void* operator new(size_t, void* p) { return p; }
// Allocates and initializes an object before passing it to the receiving object.
// FUNCTION: 0x004242D0
void Holder::FUN_004242D0()
{
    void* mem = FeslAlloc(12);
    FUN_0041F530(mem ? new (mem) FeslObj : 0);
}

