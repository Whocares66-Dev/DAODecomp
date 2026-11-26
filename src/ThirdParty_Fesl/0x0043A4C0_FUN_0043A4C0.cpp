struct FeslElem32 {
    int data[8];
};

struct FeslVecAlloc {
    int unk0;
    void FUN_0041CEC0(void* p, int bytes);
};

struct FeslVec32 {
    FeslElem32* first;
    FeslElem32* last;
    FeslElem32* end;
    FeslVecAlloc alloc;
    void FUN_00438ED0(FeslElem32* a, FeslElem32* b);
    __forceinline ~FeslVec32() throw() {
        FUN_00438ED0(first, last);
        if (first)
            alloc.FUN_0041CEC0(first, (end - first) * 32);
    }
};

// Scalar deleting destructor of a Fesl class (vftable 0x00AE56F8) owning a 32-byte-element vector at +4.
class FeslUnknown_0043A4C0 {
public:
    FeslUnknown_0043A4C0();
    virtual ~FeslUnknown_0043A4C0() throw() {}
    FeslVec32 unk04;
};

FeslUnknown_0043A4C0::FeslUnknown_0043A4C0() {}

// FUNCTION: 0x0043A4C0 FeslUnknown_0043A4C0::`scalar deleting destructor'
