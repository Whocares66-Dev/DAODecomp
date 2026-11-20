volatile int DAT_00C4BD4C;
int FUN_00A0B6F0();

namespace OC3Ent { namespace Face {
class FxAnimSet {
public:
    void FUN_00A0DB80();
    // FUNCTION: 0x00A0B7C0
    static void vfunction2();
};
}}

void OC3Ent::Face::FxAnimSet::vfunction2() {
    int value = DAT_00C4BD4C;
    if (value == 0) {
        value = FUN_00A0B6F0();
        DAT_00C4BD4C = value;
    }
    reinterpret_cast<OC3Ent::Face::FxAnimSet*>(value)->FUN_00A0DB80();
}
