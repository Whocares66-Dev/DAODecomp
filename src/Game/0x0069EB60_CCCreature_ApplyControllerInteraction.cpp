// Candidate for 0x0069EB60 CCCreature::ApplyControllerInteraction.

class PhysicsController {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void SetInteractionState(int state);
};

class CCCreature {
public:
    int pad0[0x1AC / 4];
    unsigned char unk1AC;                  // 0x1AC
    char pad1[0x770 - 0x1AD];
    PhysicsController* physicsController;  // 0x770
    void ApplyControllerInteraction(bool flag);
};

// FUNCTION: 0x0069EB60
void CCCreature::ApplyControllerInteraction(bool flag)
{
    if (physicsController == 0)
    {
        return;
    }
    if (flag && unk1AC != 0)
    {
        physicsController->SetInteractionState(0);
        return;
    }
    physicsController->SetInteractionState(1);
}
