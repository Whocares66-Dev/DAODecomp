#pragma once
#include "Renderer/ISubmissionOperation.h"

namespace Renderer
{
class SOSMBindBackbuffer : public Renderer::ISubmissionOperation
{
  public:
    virtual void Execute(void *objects); // override slot 1, matched, 0x0046F600
    SOSMBindBackbuffer();
    virtual int Get();
};
} // namespace Renderer
