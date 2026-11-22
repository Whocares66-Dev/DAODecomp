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

// Supply the draw-weapon declarations alongside Actor's other nested action.
#define ActionSpeakLine ActionSpeakLine; class ActionDrawWeapon; \
    void* GetEntity(); CAppearance* GetAppearanceRecord()
#include "EC/Cutscene/Actor/Action.h"
#undef ActionSpeakLine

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

// The recovered constructor passes both base arguments as void pointers.
#define Action(reader, actor) Action(static_cast<Gff4::StructReader*>(reader), \
                                    static_cast<EC::Cutscene::Actor*>(actor))
