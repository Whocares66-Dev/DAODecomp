// Candidate for 0x006BA870 CCCreature::EndManualPlacement.

class CCCreature {
public:
    int pad0[0x420 / 4];           // 0x000 - 0x41F
    unsigned char manualPlacement; // 0x420
    void SnapToGround(bool skipOverlapTest);
    void EndManualPlacement();
};

// FUNCTION: 0x006BA870
void CCCreature::EndManualPlacement()
{
    if (manualPlacement != 0) {
        manualPlacement = 0;
        SnapToGround(false);
    }
}
