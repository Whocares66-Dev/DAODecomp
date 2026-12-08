#pragma once

#include "EC/Cutscene/Actor/Action.h"

#include "SoundEventInstance.h"
#include "SoundEmitter.h"
typedef SoundEmitter Emitter;

namespace EC
{
namespace Cutscene
{
class Actor::ActionSound : public Actor::Action
{
  public:
    ActionSound(Gff4::StructReader *, Actor *);
    virtual ~ActionSound();
    virtual void Update(float, float);
    virtual void Stop();
    virtual void SetPaused(bool);
    virtual bool vf18(); // 0x004137C0
    SoundEventInstance *event;
    ECBase::ECString eventPath;
    unsigned char playing;
};
} // namespace Cutscene
} // namespace EC
