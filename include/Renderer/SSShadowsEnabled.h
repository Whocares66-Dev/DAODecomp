#pragma once

#include "Renderer/ISubmissionSwitch.h"

namespace Renderer
{
class SSShadowsEnabled : public ISubmissionSwitch
{
  public:
    SSShadowsEnabled()
    {
        owner = 0;
    }
    virtual ~SSShadowsEnabled()
    {
    }
    virtual bool IsEnabled();
    virtual int vf08();
};
} // namespace Renderer
