#include <stdlib.h>
extern "C" int __cdecl printf(const char*, ...);
struct Allocator {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual void* alloc(unsigned, int);
};
struct Context;
struct Object { Object* FUN_00428A90(Context*); };
struct Context { char pad[0xd4]; Object* unkD4; };
extern Allocator* DAT_00C1D9E0;
extern Context* DAT_00C1D9E4;
static __forceinline Object* Make(Context* context) {
    void* p;
    if (DAT_00C1D9E0) p = DAT_00C1D9E0->alloc(0x1c, 0);
    else p = malloc(0x1c);
    if (p) return ((Object*)p)->FUN_00428A90(context);
    return 0;
}
// Allocates and initializes the object held at offset 0xd4.
// FUNCTION: 0x00429B90
void FUN_00429B90() {
    Context* context = DAT_00C1D9E4;
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    DAT_00C1D9E4->unkD4 = Make(context);
}
