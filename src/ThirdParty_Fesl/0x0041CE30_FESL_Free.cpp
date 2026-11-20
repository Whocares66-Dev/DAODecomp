#include <stdio.h>
#include <stdlib.h>
extern struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void Free(void*, int);
} *DAT_00C1D9E0;
struct FESL { static void Free(void*, unsigned, unsigned); };
// FUNCTION: 0x0041CE30
void FESL::Free(void* p, unsigned tag, unsigned value)
{
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0) DAT_00C1D9E0->Free(p, 0);
    else free(p);
}
