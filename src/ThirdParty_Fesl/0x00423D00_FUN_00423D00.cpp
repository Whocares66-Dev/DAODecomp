// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
// Scalar deleting destructor of FeslUnknown_00423D00 (vftable 0x00AE1C90, DirtySDK::NetCrit wrapper).

namespace DirtySDK {
struct NetCrit;
void NetCritKill(NetCrit* crit);
}

struct FeslUnknown_00423D00 {
    FeslUnknown_00423D00() {}
    virtual ~FeslUnknown_00423D00() {
        DirtySDK::NetCritKill(crit);
        crit = 0;
    }
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    DirtySDK::NetCrit* crit;
};

struct FeslUnknown_00423D00_Concrete : FeslUnknown_00423D00 {
    virtual void vf04() {}
    virtual void vf08() {}
};

// Kills and clears the owned DirtySDK::NetCrit pointer, then frees this if bit 0 is set.
// FUNCTION: 0x00423D00 FeslUnknown_00423D00::`scalar deleting destructor'
FeslUnknown_00423D00* Emit_00423D00() {
    return new FeslUnknown_00423D00_Concrete;
}
