#include "RootMotion.h"  // verified class header (tools/adopt.py)


class AnimationObject {
public:
    int pad0[0x80 / 4];
    RootMotion rootMotion;  // 0x80
};

class AnimHolder {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();
    virtual void vf5();  virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual AnimationObject* GetAnimation();  // slot 24 (+0x60)
};

class CCCreature {
public:
    int pad0[0x70 / 4];
    AnimHolder animHolder;  // 0x70
    void ResetRootMotion();
};

// FUNCTION: 0x006A2150
void CCCreature::ResetRootMotion()
{
    AnimationObject* anim = animHolder.GetAnimation();
    if (anim != 0)
    {
        anim->rootMotion.Reset();
    }
}
