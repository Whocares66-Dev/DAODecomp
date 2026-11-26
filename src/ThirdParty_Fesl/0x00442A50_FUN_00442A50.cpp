// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-

namespace Fesl {

class FeslUnknown_00420D60 {
public:
    ~FeslUnknown_00420D60();
};

class FeslUnknown_00442A50 {
public:
    FeslUnknown_00442A50();
    void FUN_004428E0();
    virtual ~FeslUnknown_00442A50() {
        FUN_004428E0();
    }

    char pad04[0x1C];
    FeslUnknown_00420D60 unk20;
};

// Scalar deleting destructor of FeslUnknown_00442A50 (vftable 0x00AE59E0, slot 0).
// FUNCTION: 0x00442A50 Fesl::FeslUnknown_00442A50::`scalar deleting destructor'
FeslUnknown_00442A50::FeslUnknown_00442A50() {}

}
