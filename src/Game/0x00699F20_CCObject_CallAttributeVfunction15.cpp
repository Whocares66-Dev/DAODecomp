// Candidate for 0x00699F20 CCObject::CallAttributeVfunction15.

class CGameObject {
public:
    virtual ~CGameObject();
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
    int pad0[14];
};

class SEffectsHolderLike {
public:
    virtual ~SEffectsHolderLike();
    virtual void s04();
    virtual void s08();
    virtual void s0C();
    virtual void s10();
    virtual void s14();
    virtual void s18();
    virtual void s1C();
    virtual void s20();
    virtual void CallAttributeVfunction15();
};

class CCObject : public CGameObject, public SEffectsHolderLike {
public:
    virtual void CallAttributeVfunction15();
};

// FUNCTION: 0x00699F20
void CCObject::CallAttributeVfunction15()
{
    vf38();
}
