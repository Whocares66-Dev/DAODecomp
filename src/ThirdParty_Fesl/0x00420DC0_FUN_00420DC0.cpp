#include <stdio.h>
extern struct {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6();
    virtual void* Allocate(unsigned, int);
} *DAT_00C1D9E0;
// Allocates and appends a node, returning its payload.
// FUNCTION: 0x00420DC0
void* __fastcall FUN_00420DC0(int* list, void*, unsigned size) {
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    int* node = (int*)DAT_00C1D9E0->Allocate(size + 4, 0);
    *node = 0;
    if (!list[2]) {
        ++list[0];
        list[1] = (int)node;
        list[2] = (int)node;
        return node + 1;
    }
    *(int*)list[2] = (int)node;
    ++list[0];
    list[2] = (int)node;
    return node + 1;
}
