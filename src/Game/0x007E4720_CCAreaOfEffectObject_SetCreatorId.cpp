// Candidate for 0x007E4720 CCAreaOfEffectObject::SetCreatorId. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCAreaOfEffectObject {
public:
    int pad0[0x4ac / 4];
    unsigned int creatorId;
    void SetCreatorId(unsigned int creatorId);
};

// FUNCTION: 0x007E4720
void CCAreaOfEffectObject::SetCreatorId(unsigned int creatorId)
{
    this->creatorId = creatorId;
}
