#pragma once
#include "Renderer/ISubmissionOperation.h"

namespace Renderer {
class SOSMRenderFadedSpeedTrees : public Renderer::ISubmissionOperation {
public:
    virtual void Execute() { Execute(0); }
    void Execute(void* objects);  // 0x0046F590
    SOSMRenderFadedSpeedTrees();
    virtual void Get();
};
}
