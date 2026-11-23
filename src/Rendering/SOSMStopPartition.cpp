#include "../../include/Renderer/SOSMStopPartition.h"

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

namespace Renderer {
struct ShadowMaps {
    static void StopPartition();
};
}

// From src/Rendering/0x0046F540_Renderer_SOSMStopPartition_SOSMStopPartition.cpp
// FUNCTION: 0x0046F540
Renderer::SOSMStopPartition::SOSMStopPartition() : ISubmissionOperation((void*)2)
{
}

// From src/Rendering/0x0046F560_Renderer_SOSMStopPartition_Execute.cpp
// FUNCTION: 0x0046F560
void Renderer::SOSMStopPartition::Execute(void* objects)
{
    Renderer::ShadowMaps::StopPartition();
}
