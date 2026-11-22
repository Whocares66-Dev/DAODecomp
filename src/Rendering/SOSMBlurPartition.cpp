#include "../../include/Renderer/SOSMBlurPartition.h"

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* unused)
{
    unk4 = 0;
    unk8 = (int)unused;
}

namespace Renderer {
struct ShadowMaps {
    static void BlurPartition(void* partition);
};
}

// From src/Rendering/0x0046F5A0_Renderer_SOSMBlurPartition_SOSMBlurPartition.cpp
// FUNCTION: 0x0046F5A0
Renderer::SOSMBlurPartition::SOSMBlurPartition(void* partition)
    : ISubmissionOperation((void*)0)
{
    this->partition = partition;
}

// From src/Rendering/0x0046F5C0_Renderer_SOSMBlurPartition_Execute.cpp
// FUNCTION: 0x0046F5C0
void Renderer::SOSMBlurPartition::Execute(void* objects)
{
    Renderer::ShadowMaps::BlurPartition(this->partition);
}

