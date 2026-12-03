#pragma once
#include "Renderer/ISubmissionOperation.h"
#include "Renderer/FrameBufferEffects.h"
namespace Renderer
{

class SOFBEffectEventTrigger : public ISubmissionOperation
{
  public:
    SOFBEffectEventTrigger(int kind, int event);
    virtual void Execute(void *objects);
    virtual int Get();
    int eventId;
};
} // namespace Renderer
