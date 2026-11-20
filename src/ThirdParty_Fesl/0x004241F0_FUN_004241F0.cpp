#include <stdlib.h>
#include <stdio.h>
struct FeslAllocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* allocate(unsigned, int); };
extern FeslAllocator* DAT_00C1D9E0;
extern void* PTR_FUN_00AE2668[];
struct Receiver {
    void FUN_0041F530(void*);
    void FUN_004241F0();
};
static __forceinline int* Init(int* p) { p[1] = 0; p[2] = 0; p[0] = (int)PTR_FUN_00AE2668; return p; }
// Allocates and initializes a small object, then passes it to the receiver.
// FUNCTION: 0x004241F0
void Receiver::FUN_004241F0() {
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    int* p;
    if (DAT_00C1D9E0) p = (int*)DAT_00C1D9E0->allocate(12, 0);
    else p = (int*)malloc(12);
    FUN_0041F530(p ? Init(p) : 0);
}
