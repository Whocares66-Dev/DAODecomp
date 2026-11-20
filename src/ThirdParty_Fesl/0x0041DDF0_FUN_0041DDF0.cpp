#include <string.h>
#include <stdio.h>
namespace Allocator {
typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18();
    virtual void* allocate(unsigned, int);
} Interface;
}
extern Allocator::Interface *DAT_00C1D9E0;
typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28();
    int pad04[3];
    void* unk10;
    unsigned unk14;
    void FUN_0041DDF0(unsigned size);
} FUN_0041DDF0_context;
// Resets and allocates a zero-filled buffer with additional capacity.
// FUNCTION: 0x0041DDF0
void FUN_0041DDF0_context::FUN_0041DDF0(unsigned size) {
    f28();
    unk14 = (size & ~7) + 128;
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    unk10 = DAT_00C1D9E0->allocate(unk14, 0);
    memset(unk10, 0, unk14);
}


