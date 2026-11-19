namespace Physics {

struct GroupsMask {
    unsigned int bits[4];
};

class NxActorLike {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E(); virtual void vf1F();
    virtual void vf20(); virtual void vf21(); virtual void vf22();
    virtual void SetGroupsMaskRaw(const GroupsMask* m);   // slot 0x23 (0x8c)
    virtual unsigned int* GetGroupsMaskRef(unsigned int* out); // slot 0x24 (0x90)
};

class ActorHolder {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual NxActorLike** GetActorPtr();                  // slot 0x14 (0x50)
};

class PhysicsParticleActor {
public:
    virtual void Slot0();
    void* unk4;
    ActorHolder* unk8;
    void SetGroupsMaskBits(unsigned int mask, bool on);
};

}

// FUNCTION: 0x00819A40
void Physics::PhysicsParticleActor::SetGroupsMaskBits(unsigned int mask, bool on)
{
    NxActorLike** pp = unk8->GetActorPtr();
    GroupsMask o;
    GroupsMask m;
    if (on) {
        m.bits[0] = *(*pp)->GetGroupsMaskRef(&o.bits[0]) | mask;
    } else {
        m.bits[0] = *(*pp)->GetGroupsMaskRef(&o.bits[0]) & ~mask;
    }
    m.bits[1] = 0;
    m.bits[2] = 0;
    m.bits[3] = 0;
    (*pp)->SetGroupsMaskRaw(&m);
}
