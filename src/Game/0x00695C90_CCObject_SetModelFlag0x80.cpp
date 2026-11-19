// Candidate for 0x00695C90 CCObject::SetModelFlag0x80.

class AnimObj {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual void SetFlagA(int v);  // slot 39 (+0x9C)
    virtual void SetFlagB(int v);  // slot 40 (+0xA0)
};

struct AnimSub {
    int pad0;
    AnimObj* obj;
};

struct AnimRef {
    int pad0[6];
    AnimSub* sub;
};

class SEffectsHolder {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual AnimRef* GetAnimation();  // slot 24 (+0x60)
};

class CCObject {
public:
    int pad0[0x1C];
    SEffectsHolder fx;
    void SetModelFlag0x80(unsigned char set);
};

// FUNCTION: 0x00695C90
void CCObject::SetModelFlag0x80(unsigned char set)
{
    AnimRef* a = fx.GetAnimation();
    if (a) {
        AnimObj* o = a->sub->obj;
        if (o) {
            if (set)
                o->SetFlagA(0x80);
            else
                o->SetFlagB(0x80);
        }
    }
}
