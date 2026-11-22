#include "../../include/Renderer/SOSMStartPartition.h"

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

namespace Renderer {
struct ShadowMaps {
    static void StartPartition(void* partition);
};
}

// From src/Rendering/0x0046F510_Renderer_SOSMStartPartition_SOSMStartPartition.cpp
// FUNCTION: 0x0046F510
Renderer::SOSMStartPartition::SOSMStartPartition(int partition)
    : ISubmissionOperation(0)
{
    this->partition = partition;
}

// From src/Rendering/0x0046F530_Renderer_SOSMStartPartition_Execute.cpp
// FUNCTION: 0x0046F530
void Renderer::SOSMStartPartition::Execute(void* objects)
{
    Renderer::ShadowMaps::StartPartition(this->unk0C);
}
