class LookAt {
public:
    void Disable();
    void Enable();
};

class CCBase0 {
public:
    virtual ~CCBase0();
    int pad0[(0x70 - 4) / 4];
};

class CCObject {
public:
    virtual void SetAnimationPaused(bool paused);
};

class CCCreature : public CCBase0, public CCObject {
public:
    LookAt* GetLookAt();
    virtual void SetAnimationPaused(bool paused);
};

// FUNCTION: 0x0069F590
void CCCreature::SetAnimationPaused(bool paused)
{
    CCObject::SetAnimationPaused(paused);
    if (paused)
        GetLookAt()->Disable();
    else
        GetLookAt()->Enable();
}
