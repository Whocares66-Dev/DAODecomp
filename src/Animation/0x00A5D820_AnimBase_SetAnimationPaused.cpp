// Candidate for 0x00A5D820 AnimBase::SetAnimationPaused. Check: python tools/daocheck.py <this file>

class AnimModel {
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
    virtual AnimModel* vf4C();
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
    virtual void vf8C();
    virtual void vf90(double v);
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0xec - 0x1c];
    float pauseFactor;
    void SetAnimationPaused(unsigned char paused);
};

// FUNCTION: 0x00A5D820
void AnimBase::SetAnimationPaused(unsigned char paused)
{
    float f = paused ? 0.0f : 1.0f;
    AnimModel* m = modelLods->currentModel;
    if (m != 0) {
        AnimModel* s = m->vf4C();
        if (s != 0) {
            s->vf90((double)f);
        }
    }
    pauseFactor = f;
}
