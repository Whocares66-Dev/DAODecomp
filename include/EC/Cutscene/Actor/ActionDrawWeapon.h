#pragma once
#include "CRules.h"
#include "Gff4/StructReader.h"

class CAppearance {
public:
    unsigned short GetSlotBaseItem(unsigned char slot);
    char pad0[0x50];
    unsigned char gender;
    char pad1[0x58 - 0x51];
    unsigned short appearanceType;
};

namespace EC { namespace Cutscene {
class Actor {
public:
    void* GetEntity();
    CAppearance* GetAppearanceRecord();
    class Action;
    class ActionDrawWeapon;
};

class Actor::Action {
public:
    Action(void* reader, void* actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    char pad0[0xc];
    Actor* actor;
    char pad14[0x14];
};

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
