class AnimState {
public:
    virtual void unk0() {}
    virtual void unk1() {}
    virtual void unk2() {}
    virtual void unk3() {}
    virtual void unk4() {}
    virtual void unk5() {}
    virtual void unk6() {}
    virtual void unk7() {}
};

class AnimController {
public:
    virtual void unk0() {}
    virtual void unk1() {}
    virtual void unk2() {}
    virtual void unk3() {}
    virtual void unk4() {}
    virtual void unk5() {}
    virtual void unk6() {}
    virtual void unk7() {}
    virtual void unk8() {}
    virtual void unk9() {}
    virtual void unk10() {}
    virtual void unk11() {}
    virtual void unk12() {}
    virtual void unk13() {}
    virtual void unk14() {}
    virtual void unk15() {}
    virtual void unk16() {}
    virtual void unk17() {}
    virtual void unk18() {}
    virtual void unk19() {}
    virtual void unk20() {}
    virtual void unk21() {}
    virtual void unk22() {}
    virtual void unk23() {}
    virtual AnimState* GetAnimState() { return 0; }
};

// keeps its own CCPlaceable: C2065 'pad0' : undeclared identifier
class CCPlaceable {
public:
    int pad0[0x70 / 4];
    int pad1[(0x6d4 - 0x70) / 4];
    unsigned char loadFinished;
    void ReleaseAnimationState();
};

// FUNCTION: 0x0074BB90
void CCPlaceable::ReleaseAnimationState()
{
    AnimController* ctl = (AnimController*)&pad0[0x70 / 4];
    AnimState* s = ctl->GetAnimState();
    if (s != 0)
        s->unk7();
    loadFinished = 0;
}
