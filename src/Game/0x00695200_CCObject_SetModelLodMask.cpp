#include "CCObject.h"
// Candidate for 0x00695200 CCObject::SetModelLodMask.

class AnimBase {
public:
    void SetRequestedLods(unsigned int mask, int arg);
};

class EffectsSub {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual AnimBase* GetAnimation();
};


// FUNCTION: 0x00695200
void CCObject::SetModelLodMask(unsigned int mask)
{
    AnimBase* a = GetAnimation();
    if (a != 0) {
        a->SetRequestedLods(mask, 1);
    }
}
