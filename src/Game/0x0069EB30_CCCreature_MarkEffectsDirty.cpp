// Candidate for 0x0069EB30 CCCreature::MarkEffectsDirty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCCreature {
public:
    int pad0[755];      // 0x000 - 0xBCB
    char pad1;          // 0xBCC
    bool effectsDirty;  // 0xBCD
    void MarkEffectsDirty();
};

// FUNCTION: 0x0069EB30
void CCCreature::MarkEffectsDirty()
{
    effectsDirty = true;
}
