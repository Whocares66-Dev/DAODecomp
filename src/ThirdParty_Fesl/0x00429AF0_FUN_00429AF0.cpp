// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-

namespace Fesl {

class FeslUnknown_0041CC30 {
public:
    virtual ~FeslUnknown_0041CC30() {}
};

class FeslUnknown_00429AF0 : public FeslUnknown_0041CC30 {
public:
    FeslUnknown_00429AF0();
    void FUN_0041F450();
    virtual ~FeslUnknown_00429AF0() {
        FUN_0041F450();
    }
};

// Scalar deleting destructor of FeslUnknown_00429AF0 (vftable 0x00AE35FC, base 0x00AE1944).
// FUNCTION: 0x00429AF0 Fesl::FeslUnknown_00429AF0::`scalar deleting destructor'
FeslUnknown_00429AF0::FeslUnknown_00429AF0() {}

}
