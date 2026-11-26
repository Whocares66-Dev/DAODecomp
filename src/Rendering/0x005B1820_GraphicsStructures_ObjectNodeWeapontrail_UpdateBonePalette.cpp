// Candidate for 0x005B1820 GraphicsStructures::ObjectNodeWeapontrail::UpdateBonePalette.

namespace GraphicsStructures {

class IRenderableNodeStandIn {
public:
    int pad0[16];
    char unk40;
    char unk41;
    char unk42;
    void UpdateBonePalette();
};

class ObjectNodeWeaponBase {
public:
    int pad0[0x60];
};

class ObjectNodeWeapontrail : public ObjectNodeWeaponBase, public IRenderableNodeStandIn {
public:
    void UpdateTrail();
};

// FUNCTION: 0x005B1820
void IRenderableNodeStandIn::UpdateBonePalette() {
    if (unk40 == 0 && unk42 == 0) {
        return;
    }
    static_cast<ObjectNodeWeapontrail&>(*this).UpdateTrail();
}

}
