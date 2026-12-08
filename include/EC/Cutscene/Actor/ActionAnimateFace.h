#pragma once

#include "ECBase/ECString.h"
#include "EC/Cutscene/Actor/Action.h"
#include "LocString.h"
#include "FacialAnimation/FacialAnimationPlayer.h"

namespace EC
{
namespace Cutscene
{
typedef FacialAnimation::FacialAnimationPlayer FacialAnimationPlayer;
typedef ::CutscenePlayer CutscenePlayer;
class Actor::ActionAnimateFace : public Actor::Action
{
  public:
    ActionAnimateFace(Gff4::StructReader *, Actor *);
    virtual ~ActionAnimateFace();
    virtual void Update(float, float);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused(bool);
    virtual bool vf18(); // 0x004137C0
    ECBase::ECString wsA;
    ECBase::ECString wsB;
    unsigned char pendingStart;
    char pad_0061[3];
    int headMove;
    LocString loc68;
};
} // namespace Cutscene
} // namespace EC
