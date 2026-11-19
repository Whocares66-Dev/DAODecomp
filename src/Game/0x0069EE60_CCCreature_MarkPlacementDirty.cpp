// Candidate for 0x0069EE60 CCCreature::MarkPlacementDirty.

class CCCreature {
public:
    int pad0[0xB40 / 4];       // 0x000 - 0xB3F
    unsigned char placementDirty;   // 0xB40
    unsigned char applyAtOnce;      // 0xB41
    void MarkPlacementDirty(bool applyAtOnce);
};

// FUNCTION: 0x0069EE60
void CCCreature::MarkPlacementDirty(bool applyAtOnce)
{
    placementDirty = 1;
    this->applyAtOnce = applyAtOnce;
}
