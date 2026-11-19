// Candidate for 0x006AAE00 CCCreature::SetCursorTargeted. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCCreature {
public:
    int pad0[0xA10 / 4];   // 0x000 - 0xA0F
    bool cursorTargeted;   // 0xA10
    void UpdateSelectionRing(int unk);
    void SetCursorTargeted(bool targeted);
};

// FUNCTION: 0x006AAE00
void CCCreature::SetCursorTargeted(bool targeted)
{
    cursorTargeted = targeted;
    UpdateSelectionRing(0);
}
