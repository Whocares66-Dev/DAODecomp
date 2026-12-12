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

inline TriggerEventObj::~TriggerEventObj()
{
}
} // namespace Physics
