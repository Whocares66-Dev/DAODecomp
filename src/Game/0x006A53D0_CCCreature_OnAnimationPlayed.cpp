// Candidate for 0x006A53D0 CCCreature::OnAnimationPlayed. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCObject {
public:
    virtual void OnAnimationPlayed();
};

class CCCreature : public CCObject {
public:
    void ResumeLookAt();
    virtual void OnAnimationPlayed();
};

// FUNCTION: 0x006A53D0
void CCCreature::OnAnimationPlayed()
{
    CCObject::OnAnimationPlayed();
    ResumeLookAt();
}
