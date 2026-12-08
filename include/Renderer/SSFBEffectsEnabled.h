#pragma once

#include "Renderer/ISubmissionSwitch.h"

namespace Renderer
{
class SSFBEffectsEnabled : public ISubmissionSwitch
{
  public:
    SSFBEffectsEnabled()
    {
        owner = 0;
    }
    virtual ~SSFBEffectsEnabled()
    {
    }
    virtual bool IsEnabled();
    virtual int vf08();
};
} // namespace Renderer
