#pragma once
#include "CRules.h"
#include "CAppearance.h"

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionDrawWeapon : public Actor::Action
{
  public:
    ActionDrawWeapon(Gff4::StructReader *gffStruct, Actor *actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    void AttachSlot(unsigned char slot, unsigned int columnHash);
    bool drawMain;
    bool drawOff;
};
} // namespace Cutscene
} // namespace EC
