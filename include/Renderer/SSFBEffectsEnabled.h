#pragma once

#include "Renderer/ISubmissionSwitch.h"

namespace Renderer
{
class SSFBEffectsEnabled : public ISubmissionSwitch
{
  public:
    virtual ~SSFBEffectsEnabled()
    {
    }
    virtual bool IsEnabled();
    virtual void vf08();
    int unk04;
};
} // namespace Renderer
