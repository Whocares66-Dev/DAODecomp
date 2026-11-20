#include <stdio.h>
#include <stdlib.h>
extern struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void Free(void*, int);
} *DAT_00C1D9E0;
struct Holder {
    void* begin;
    void* end;
    int unk8, unkC;
    void* inlineBuf;
    void __thiscall Destroy(void* a, void* b);
    void FUN_0042ED10();
};
// Destroys the range and frees the buffer unless it is the inline one.
// FUNCTION: 0x0042ED10
void Holder::FUN_0042ED10()
{
    Destroy(begin, end);
    void* p = begin;
    if (p && p != inlineBuf) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) DAT_00C1D9E0->Free(p, 0);
        else free(p);
    }
}
