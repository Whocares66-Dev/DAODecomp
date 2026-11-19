// Candidate for 0x0069E480 CCCreature::SetIsPlayerCharacter. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCCreature {
public:
    int pad0[0x7D4 / 4];       // 0x000 - 0x7D3
    unsigned char charType;    // 0x7D4
    void SetIsPlayerCharacter(unsigned char isPlayerCharacter);
};

// FUNCTION: 0x0069E480
void CCCreature::SetIsPlayerCharacter(unsigned char isPlayerCharacter)
{
    charType = isPlayerCharacter;
}
