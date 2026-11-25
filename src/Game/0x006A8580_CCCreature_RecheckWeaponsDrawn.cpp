// Candidate for 0x006A8580 CCCreature::RecheckWeaponsDrawn.

#include "CCObject.h"
#include "CCCreature.h"
void* operator new(unsigned int size);

#include "CDataArrays.h"


class ArrayHolder {
public:
    CDataArrays* ptr;
    ArrayHolder(CDataArrays* p) { ptr = p; }
    ~ArrayHolder() {}
};

class CCCombatData {
public:
    char pad0[0xA];
    unsigned char templateWeaponsDrawn;  // 0xA
    unsigned char WeaponsDrawn();
};



// FUNCTION: 0x006A8580
bool CCCreature::RecheckWeaponsDrawn(bool a, bool b)
{
    CCCombatData* cd = combatData;
    unsigned char t = cd->templateWeaponsDrawn;
    unsigned char w = cd->WeaponsDrawn();
    if (w == t && !b)
    {
        return false;
    }
    CCCombatData* cd2 = combatData;
    if (a)
    {
        if (cd2->templateWeaponsDrawn == 1)
        {
            SetCombatTrees(1);
            HandleEquipAnimationEvent(3);
            HandleEquipAnimationEvent(4);
        }
    }
    else
    {
        unsigned char tw = cd2->templateWeaponsDrawn;
        int value = 2;
        if (tw)
        {
            value = 1;
        }
        ArrayHolder h(new CDataArrays());
        h.ptr->SetInteger(0, value);
        QueueNewCommand(0x27, (int)h.ptr, 0, 0, 0, 0, 0);
    }
    return true;
}
