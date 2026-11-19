// Candidate for 0x00797410 Equipment::GetActiveWeaponSet. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
    struct Attribute {
        int unk0;
        void Get();  // 0x0053CC40, plain ret, no stack arguments
    };
}

class Equipment {
public:
    int pad0[4];                          // up to +0x10
    SmartData::Attribute activeWeaponSet; // +0x10
    void GetActiveWeaponSet();
};

// FUNCTION: 0x00797410
void Equipment::GetActiveWeaponSet() {
    activeWeaponSet.Get();
}
