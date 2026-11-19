// Candidate for 0x00695640 CCObject::CanGlow.

class EffectsSub {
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
    virtual unsigned char IsActive();
};

class CCObject {
public:
    int pad0[0x1c];
    EffectsSub fx;
    int pad1[(0x23c - 0x74) / 4];
    unsigned char shownInRoom;
    int pad2[(0x42c - 0x240) / 4];
    unsigned char interactive;
    bool CanGlow();
};

// FUNCTION: 0x00695640
bool CCObject::CanGlow()
{
    if (shownInRoom != 0) {
        if (fx.IsActive() && interactive != 0) {
            return true;
        }
    }
    return false;
}
