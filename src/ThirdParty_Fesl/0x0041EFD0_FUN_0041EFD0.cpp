#include <stdio.h>
struct FeslAllocator {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void Free(void*, int);
};
extern FeslAllocator* DAT_00C1D9E0;
struct FeslBase {
    virtual ~FeslBase() throw() {}
};
struct FeslObject : FeslBase {
    void* unk04;
    int unk08;
    void* unk0C;
    virtual ~FeslObject() throw();
};
// Releases two allocator-owned buffers.
// FUNCTION: 0x0041EFD0
FeslObject::~FeslObject() throw() {
    if (unk04) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        DAT_00C1D9E0->Free(unk04, 0);
        unk04 = 0;
    }
    if (unk0C) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        DAT_00C1D9E0->Free(unk0C, 0);
        unk0C = 0;
    }
}
