#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
struct FeslAllocator {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual void* Allocate(unsigned, int);
};
struct FeslObject { void* FUN_0042FE80(); };
extern FeslAllocator* DAT_00C1D9E0;
extern void* DAT_00C1D9E4;
// Initializes the global FESL object using the configured allocator.
// FUNCTION: 0x00430B10
void* FUN_00430B10() {
    if (!DAT_00C1D9E4) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        void* p;
        if (DAT_00C1D9E0) p = DAT_00C1D9E0->Allocate(0x764, 0);
        else p = malloc(0x764);
        if (p) DAT_00C1D9E4 = ((FeslObject*)p)->FUN_0042FE80();
        else DAT_00C1D9E4 = 0;
    }
    return DAT_00C1D9E4;
}


