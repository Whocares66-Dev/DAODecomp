#include "../../include/KDCreatureNode.h"

class CCCreature {
public:
    virtual void vf000(); virtual void vf004(); virtual void vf008(); virtual void vf00C();
    virtual void vf010(); virtual void vf014(); virtual void vf018(); virtual void vf01C();
    virtual void vf020(); virtual void vf024(); virtual void vf028(); virtual void vf02C();
    virtual void vf030(); virtual void vf034(); virtual void vf038(); virtual void vf03C();
    virtual void vf040(); virtual void vf044(); virtual void vf048(); virtual void vf04C();
    virtual void vf050(); virtual void vf054(); virtual void vf058(); virtual void vf05C();
    virtual void vf060(); virtual void vf064(); virtual void vf068(); virtual void vf06C();
    virtual void vf070(); virtual void vf074(); virtual void vf078(); virtual void vf07C();
    virtual void vf080(); virtual void vf084(); virtual void vf088(); virtual void vf08C();
    virtual void vf090(); virtual void vf094(); virtual void vf098(); virtual void vf09C();
    virtual void vf0A0(); virtual void vf0A4(); virtual void vf0A8(); virtual void vf0AC();
    virtual void vf0B0(); virtual void vf0B4(); virtual void vf0B8(); virtual void vf0BC();
    virtual void vf0C0(); virtual void vf0C4(); virtual void vf0C8(); virtual void vf0CC();
    virtual void vf0D0(); virtual void vf0D4(); virtual void vf0D8(); virtual void vf0DC();
    virtual void vf0E0(); virtual void vf0E4(); virtual void vf0E8(); virtual void vf0EC();
    virtual void vf0F0(); virtual void vf0F4(); virtual void vf0F8(); virtual void vf0FC();
    virtual void vf100(); virtual void vf104(); virtual void vf108(); virtual void vf10C();
    virtual void vf110(); virtual void vf114(); virtual void vf118(); virtual void vf11C();
    virtual void vf120(); virtual void vf124(); virtual void vf128(); virtual void vf12C();
    virtual void vf130(); virtual void vf134(); virtual void vf138(); virtual void vf13C();
    virtual void vf140(); virtual void vf144(); virtual void vf148(); virtual void vf14C();
    virtual void vf150(); virtual void vf154(); virtual void vf158(); virtual void vf15C();
    virtual void vf160(); virtual void vf164(); virtual void vf168(); virtual void vf16C();
    virtual void vf170(); virtual void vf174(); virtual void vf178(); virtual void vf17C();
    virtual void vf180(); virtual void vf184(); virtual void vf188(); virtual void vf18C();
    virtual void vf190(); virtual void vf194(); virtual void vf198(); virtual void vf19C();
    virtual void vf1A0(); virtual void vf1A4(); virtual void vf1A8(); virtual void vf1AC();
    virtual void vf1B0(); virtual void vf1B4(); virtual void vf1B8(); virtual void vf1BC();
    virtual void vf1C0(); virtual void vf1C4(); virtual void vf1C8(); virtual void vf1CC();
    virtual int vf1D0();
    bool InPartyByte();
};

class CreatureSub {
public:
    virtual void vf000(); virtual void vf004(); virtual void vf008(); virtual void vf00C();
    virtual void vf010(); virtual void vf014(); virtual void vf018(); virtual void vf01C();
    virtual void vf020(); virtual void vf024(); virtual void vf028(); virtual void vf02C();
    virtual void vf030(); virtual void vf034(); virtual void vf038(); virtual void vf03C();
    virtual void vf040(); virtual void vf044(); virtual void vf048(); virtual void vf04C();
    virtual void vf050(); virtual void vf054(); virtual void vf058(); virtual void vf05C();
    virtual void vf060(); virtual void vf064(); virtual void vf068();
    virtual bool vf06C();
};

// From src/AI/0x0067A270_KDCreatureNode_LinkSorted.cpp
// FUNCTION: 0x0067A270
void KDCreatureNode::LinkSorted(void* nodes, unsigned int count, int axis)
{
    unsigned int n = count - 1;
    unsigned int i = 0;
    if (axis == 0) {
        if (n > 0) {
            do {
                KDCreatureNode* a = ((KDCreatureNode**)nodes)[i];
                KDCreatureNode* b = ((KDCreatureNode**)nodes)[i + 1];
                a->nextByY = b;
                i = i + 1;
            } while (i < n);
        }
    }
    else if (n > 0) {
        do {
            KDCreatureNode* a = ((KDCreatureNode**)nodes)[i];
            KDCreatureNode* b = ((KDCreatureNode**)nodes)[i + 1];
            a->nextByX = b;
            i = i + 1;
        } while (i < n);
    }
}

// From src/AI/0x0067A2F0_KDCreatureNode_SetCreature.cpp
// FUNCTION: 0x0067A2F0
void KDCreatureNode::SetCreature(void* creature, int unused)
{
    flags = 0;
    nextByX = 0;
    nextByY = 0;
    this->creature = creature;
    CCCreature* c = (CCCreature*)creature;
    if (c->vf1D0() == 1)
        flags |= 1;
    CreatureSub* sub = (CreatureSub*)((char*)creature + 0x70);
    if (sub->vf06C())
        flags |= 4;
    if (c->InPartyByte())
        flags |= 2;
}

// From src/AI/0x0067A350_KDCreatureNode_GetEntry.cpp
// FUNCTION: 0x0067A350
void KDCreatureNode::GetEntry(unsigned int* out)
{
    *out = unk4;
    out[1] = unk8;
}

// From src/AI/0x0067B810_KDCreatureNode_KDCreatureNode.cpp
// FUNCTION: 0x0067B810
KDCreatureNode::KDCreatureNode()
{
    flags = 0;
    creature = 0;
    nextByX = 0;
    nextByY = 0;
}
