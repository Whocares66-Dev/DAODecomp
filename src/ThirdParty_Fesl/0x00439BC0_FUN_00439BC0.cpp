// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "Fesl/FeslDate.h"

inline Fesl::FeslDate::~FeslDate() {}

extern int DAT_00AE56F8;

struct FeslPair32 {
    int data[8];
};

void __stdcall FUN_0041CEC0(void* p, int unused);
void __stdcall FUN_00438ED0(FeslPair32* first, FeslPair32* last);

struct FeslVecAlloc {
    char c;
};

struct FeslPairVector {
    FeslPair32* first;
    FeslPair32* last;
    FeslPair32* end;
    FeslVecAlloc alloc;

    __forceinline ~FeslPairVector() {
        ((void (__thiscall*)(FeslPairVector*, FeslPair32*, FeslPair32*))FUN_00438ED0)(this, first, last);
        if (first) {
            int n = (end - first) * sizeof(FeslPair32);
            ((void (__thiscall*)(FeslVecAlloc*, void*, int))FUN_0041CEC0)(&alloc, first, n);
        }
    }
};

struct FeslDateTimeObj {
    void* vftable;
    FeslPairVector vec;
    char pad14[0x68 - 0x14];
    Fesl::FeslDate date;

    void FUN_00439BC0();
};

// Destroys the embedded FeslDate and releases the vector storage.
// FUNCTION: 0x00439BC0
void FeslDateTimeObj::FUN_00439BC0() {
    date.Fesl::FeslDate::~FeslDate();
    _ReadWriteBarrier();
    vftable = &DAT_00AE56F8;
    vec.~FeslPairVector();
}
