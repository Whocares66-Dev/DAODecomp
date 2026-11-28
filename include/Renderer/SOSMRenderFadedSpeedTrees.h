#pragma once
#include "Renderer/ISubmissionOperation.h"

namespace Renderer
{
class SOSMRenderFadedSpeedTrees : public Renderer::ISubmissionOperation
{
  public:
    virtual void Execute(void *objects); // 0x0046F590
    SOSMRenderFadedSpeedTrees();
    virtual int Get();
};
} // namespace Renderer
