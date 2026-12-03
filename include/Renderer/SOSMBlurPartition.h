#pragma once
#include "Renderer/ISubmissionOperation.h"

namespace Renderer
{
class SOSMBlurPartition : public Renderer::ISubmissionOperation
{
  public:
    virtual void Execute(void *objects); // override slot 1, matched, 0x0046F5C0
    SOSMBlurPartition(int partition);
    virtual int Get();
    int partition;
};
} // namespace Renderer
