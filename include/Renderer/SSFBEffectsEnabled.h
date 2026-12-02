#pragma once

#include "Renderer/ISubmissionSwitch.h"

namespace Renderer
{
class SSFBEffectsEnabled : public ISubmissionSwitch
{
  public:
    SSFBEffectsEnabled() : unk04(0)
    {
    }
    virtual ~SSFBEffectsEnabled()
    {
    }
    virtual bool IsEnabled();
    virtual void vf08();
    int unk04;
};
} // namespace Renderer
