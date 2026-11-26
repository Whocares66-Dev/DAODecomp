// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-

namespace Fesl {

class FeslUnknown_00420D60 {
public:
    ~FeslUnknown_00420D60();
};

class FeslUnknown_00442A50 {
public:
    void FUN_004428E0();
    virtual ~FeslUnknown_00442A50() {
        FUN_004428E0();
    }

    char pad04[0x1C];
    FeslUnknown_00420D60 unk20;
};

class FeslUnknown_00442BF0 : public FeslUnknown_00442A50 {
public:
    FeslUnknown_00442BF0();
};

// Scalar deleting destructor of FeslUnknown_00442BF0 (vftable 0x00AE59E4, base 0x00AE59E0).
// FUNCTION: 0x00442BF0 Fesl::FeslUnknown_00442BF0::`scalar deleting destructor'
FeslUnknown_00442BF0::FeslUnknown_00442BF0() {}

}
