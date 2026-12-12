#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionPlayMovie : public Actor::Action
{
  public:
    ActionPlayMovie(Gff4::StructReader *reader, Actor *actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual bool vf18(); // 0x004137C0
    ECBase::ECString path;
    unsigned char movieStarted;
};
} // namespace Cutscene
} // namespace EC
