namespace Renderer {
class ADNoShadowCastAffinity {
public:
    int unk0;
    bool Matches(void* node) const;
};
}

class ADNoShadowCastNode {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual bool vslot8();
};

// FUNCTION: 0x0046E650
bool Renderer::ADNoShadowCastAffinity::Matches(void* node) const {
    return !((ADNoShadowCastNode*)node)->vslot8();
}
