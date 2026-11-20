#include <intrin.h>
struct Ref { int pad[3]; int count; void FUN_009802B0(); };
struct Param { int pad[30]; };
struct Owner {
    unsigned char type;
    Ref* value;
    void* Run(void** out, Param* p, int mode);
    void FUN_00983360();
    void FUN_00983E30(Param* p, Ref* r);
};

// Runs the operation, resets the value, and retains the resulting reference.
// FUNCTION: 0x00983E30
void Owner::FUN_00983E30(Param* p, Ref* r)
{
    Run((void**)&r, p, (int)r);
    FUN_00983360();
    Ref* ref = r;
    type = 5; _ReadWriteBarrier();
    value = ref;
    ++*(volatile int*)&ref->count;
    if (--*(volatile int*)&ref->count == 0)
        ref->FUN_009802B0();
}



