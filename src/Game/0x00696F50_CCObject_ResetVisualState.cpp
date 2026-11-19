// Candidate for 0x00696F50 CCObject::ResetVisualState.

class AnimBase {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void RemoveFromScene();
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void RemoveVisualEffects();
    int pad0[0x54];
    AnimBase* animBase;      // +0x154
    int unk158;
    int unk15C;
    int unk160;
    int field164;            // +0x164
    void UpdateRoom();
    void ResetVisualState();
};

// FUNCTION: 0x00696F50
void CCObject::ResetVisualState()
{
    if (field164 == 0) {
        RemoveVisualEffects();
        if (animBase != 0) {
            animBase->RemoveFromScene();
        }
        UpdateRoom();
    }
}
