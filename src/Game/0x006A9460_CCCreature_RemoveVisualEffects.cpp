// Candidate for 0x006A9460 CCCreature::RemoveVisualEffects. Check: python tools/daocheck.py <this file>

class CCObject {
public:
    void RemoveVisualEffects();
};

class CCCreature : public CCObject {
public:
    void SetSelectionVfx(int a, int b);
    void RemoveVisualEffects();
};

// FUNCTION: 0x006A9460
void CCCreature::RemoveVisualEffects()
{
    SetSelectionVfx(0, 0);
    CCObject::RemoveVisualEffects();
}
