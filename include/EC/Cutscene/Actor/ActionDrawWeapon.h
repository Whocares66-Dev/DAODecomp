#pragma once
#include "CRules.h"

class CAppearance {
public:
    unsigned short GetSlotBaseItem(unsigned char slot);
    char pad0[0x50];
    unsigned char gender;
    char pad1[0x58 - 0x51];
    unsigned short appearanceType;
};

#include "EC/Cutscene/Actor/Action.h"

namespace EC { namespace Cutscene {
class Actor::ActionDrawWeapon : public Actor::Action {
public:
    ActionDrawWeapon(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    void AttachSlot(unsigned int slot, unsigned int columnHash);
    bool unk28;
    bool unk29;
};
} }
