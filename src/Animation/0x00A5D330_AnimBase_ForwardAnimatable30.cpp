class AnimModelPart {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30(int arg);
};

class AnimModel {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual AnimModelPart* unk4C();
};

class AnimModelLods {
public:
    int unk00;
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    void ForwardAnimatable30(int arg);
};

// FUNCTION: 0x00A5D330
void AnimBase::ForwardAnimatable30(int arg)
{
    AnimModel* m = modelLods->currentModel;
    if (m) {
        AnimModelPart* p = m->unk4C();
        if (p) {
            p->unk30(arg);
        }
    }
}
