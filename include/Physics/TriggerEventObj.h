#pragma once

namespace Physics
{
struct TriggerEventObj
{
  public:
    virtual ~TriggerEventObj();
    virtual void ReadShape() = 0;
    virtual void *GetActorUserData() = 0;
};

// Inline: out of line only at 0x00838DD0, called by PhysicsTriggerReport::onTrigger's unwind funclets.
inline TriggerEventObj::~TriggerEventObj()
{
}
} // namespace Physics
