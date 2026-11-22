#include "../../include/Renderer/SOSMStopPartition.h"

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(int k) : kind(k) {}

namespace Renderer {
struct ShadowMaps {
    static void StopPartition();
};
}

// From src/Rendering/0x0046F540_Renderer_SOSMStopPartition_SOSMStopPartition.cpp
// FUNCTION: 0x0046F540
Renderer::SOSMStopPartition::SOSMStopPartition() : ISubmissionOperation(2)
{
}

// From src/Rendering/0x0046F560_Renderer_SOSMStopPartition_Execute.cpp
// FUNCTION: 0x0046F560
void Renderer::SOSMStopPartition::Execute(void* objects)
{
    Renderer::ShadowMaps::StopPartition();
}
