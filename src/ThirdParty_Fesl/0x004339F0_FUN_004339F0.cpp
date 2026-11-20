#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct FeslAlloc {
    void FUN_0041CEC0(void *p, int n) throw();
    int unk0; int* inlineBuf; char pad8[0x28];
    __forceinline void Free(int* p, int* end) {
        if (p != inlineBuf) FUN_0041CEC0(p, (end - p) * 4);
    }
};

struct FeslVec {
    int* volatile first; int* last; int* end;
    FeslAlloc alloc;

    __forceinline void Release() {
        int* p = first;
        last = p;
        if (p) alloc.Free(p, end);
    }
    virtual ~FeslVec() { _ReadWriteBarrier(); Release(); }
};

struct Inner { char pad[0x70]; int flag; };

namespace Fesl { struct FeslDate {
    int a, b;
    virtual ~FeslDate() {}
};

} struct FeslBase {
    Inner* inner;
    virtual void f() = 0;
    virtual ~FeslBase() {}
};

struct FeslDate : FeslBase {
    FeslVec v1;
    FeslVec v2;
    Fesl::FeslDate x1;
    Fesl::FeslDate x2;
    virtual void f();
    virtual ~FeslDate();
};

// Clears the owner link and destroys two buffers and two date members.
// FUNCTION: 0x004339F0
FeslDate::~FeslDate()
{
    if (inner)
        inner->flag = 0;
}




