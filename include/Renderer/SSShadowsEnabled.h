#pragma once

#include "Renderer/ISubmissionSwitch.h"

namespace Renderer
{
class SSShadowsEnabled : public ISubmissionSwitch
{
  public:
    SSShadowsEnabled() : unk04(0)
    {
    }
    virtual ~SSShadowsEnabled()
    {
    }
    virtual bool IsEnabled();
    virtual void vf08();
    int unk04;
};
} // namespace Renderer
