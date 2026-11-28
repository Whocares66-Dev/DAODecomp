#pragma once

#include "Renderer/ISubmissionSwitch.h"

namespace Renderer
{
class SSShadowsEnabled : public ISubmissionSwitch
{
  public:
    virtual ~SSShadowsEnabled()
    {
    }
    virtual bool IsEnabled();
    virtual void vf08();
    int unk04;
};
} // namespace Renderer
