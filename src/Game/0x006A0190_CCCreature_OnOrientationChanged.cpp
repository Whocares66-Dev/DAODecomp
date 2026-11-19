// Candidate for 0x006A0190 CCCreature::OnOrientationChanged. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    void OnOrientationChanged();  // 0x006955C0
};

class CCCreature : public CCObject {
public:
    int pad0[0x7D4 / 4];
    void MarkPlacementDirty(bool applyAtOnce);  // 0x0069EE60
    void OnOrientationChanged();
};

// FUNCTION: 0x006A0190
void CCCreature::OnOrientationChanged()
{
    CCObject::OnOrientationChanged();
    MarkPlacementDirty(false);
}
