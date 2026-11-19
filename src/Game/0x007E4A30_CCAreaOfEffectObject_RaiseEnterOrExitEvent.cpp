// Candidate for 0x007E4A30 CCAreaOfEffectObject::RaiseEnterOrExitEvent. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void* otherObject, unsigned char runNow);
};

class CCAreaOfEffectObject : public CCObject {
public:
    int pad0[0x4ac / 4];
    unsigned int creatorId;
    int pad1[(0x4d4 - 0x4b0) / 4];
    int abilityId;
    void RaiseEnterOrExitEvent(int entering, unsigned int creatorId, unsigned int objectId, unsigned int abilityId, int immediate);
};

// FUNCTION: 0x007E4A30
void CCAreaOfEffectObject::RaiseEnterOrExitEvent(int entering, unsigned int creatorId, unsigned int objectId, unsigned int abilityId, int immediate)
{
    creatorId = this->creatorId;
    abilityId = this->abilityId;
    CCObject::RaiseEnterOrExitEvent((unsigned char)entering, creatorId, objectId, (void*)abilityId, (unsigned char)immediate);
}
