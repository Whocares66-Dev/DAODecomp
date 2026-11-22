#include "RootMotion.h"  // verified class header (tools/adopt.py)
class AnimBase;

class AnimBase {
public:
    int pad0[0x20];
    RootMotion rootMotion;
    void SetCurrentAnimation(int animId, float speed, float blend, float startOffset, void* name, void* treeName, int startRootMotion);
};

class SEffectsHolderStub {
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
    virtual AnimBase* GetAnimation();
};

class CCObject {
public:
    int pad0[0x1C];
    SEffectsHolderStub fx;
    int pad1[0x2B];
    Math::Vector4f position;
    Vector3 orientation;
    float orientationPadding;
    void PlayOnAnimBase(unsigned int anim, float speed, float blend, float zero, void* name1, void* name2, int rootMotion);
};

// FUNCTION: 0x006958F0
void CCObject::PlayOnAnimBase(unsigned int anim, float speed, float blend, float zero, void* name1, void* name2, int rootMotion)
{
    fx.GetAnimation()->SetCurrentAnimation(anim, speed, blend, zero, name1, name2, rootMotion);
    if ((unsigned char)rootMotion != 0) {
        AnimBase* b = fx.GetAnimation();
        b->rootMotion.Init(&position, &orientation);
    }
}
