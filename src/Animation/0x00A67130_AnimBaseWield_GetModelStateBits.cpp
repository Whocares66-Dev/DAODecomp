#include "AnimModelLods.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"
class ModelStateBits {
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
    virtual void unk4C();
    virtual void unk50();
    virtual unsigned int unk54();
};

class AnimModel {
public:
    int pad0[0x1b4 / 4];
    ModelStateBits* stateBits;
};




// FUNCTION: 0x00A67130
unsigned int AnimBaseWield::GetModelStateBits()
{
    unsigned int r = AnimBase::GetModelStateBits();
    AnimModelLods** p = weaponLods;
    for (int i = 2; i != 0; --i) {
        AnimModelLods* l = *p;
        if (l) {
            AnimModel* m = (AnimModel *)(l->currentModel);
            if (m) {
                ModelStateBits* s = m->stateBits;
                if (s) r |= s->unk54();
            }
        }
        ++p;
    }
    return r;
}
