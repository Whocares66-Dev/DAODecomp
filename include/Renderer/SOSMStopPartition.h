#pragma once
#include "Renderer/ISubmissionOperation.h"

namespace Renderer
{
class SOSMStopPartition : public ISubmissionOperation
{
  public:
    SOSMStopPartition();
    virtual void Execute(void *objects);
    virtual int Get()
    {
        return 8;
    }
};
} // namespace Renderer
