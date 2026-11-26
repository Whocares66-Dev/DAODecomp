#include <intrin.h>

struct FeslBufferAlloc {
    int unk0;
    int* unk4;
    void FUN_0041CEC0(void*, int);
    __forceinline void release(int* p, int* const& end) {
        if (p != unk4)
            FUN_0041CEC0(p, (end - p) * 4);
    }
};

// Scalar deleting destructor of Fesl buffer class (vftable 0x00AE52EC).
class FeslUnknown_00433920 {
public:
    FeslUnknown_00433920();
    virtual ~FeslUnknown_00433920() throw() {
        _ReadWriteBarrier();
        int* p = unk4;
        unk8 = p;
        if (p)
            unk10.release(p, unkC);
    }
    int* unk4;
    int* unk8;
    int* unkC;
    FeslBufferAlloc unk10;
};

FeslUnknown_00433920::FeslUnknown_00433920() {}

// FUNCTION: 0x00433920 FeslUnknown_00433920::`scalar deleting destructor'
