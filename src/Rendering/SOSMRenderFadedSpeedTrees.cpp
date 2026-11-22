#include "../../include/Renderer/SOSMRenderFadedSpeedTrees.h"

Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

namespace Renderer {
void* GetViewState();
}

namespace Renderer {
struct SpeedTree {
    static void DrawFadedInstances(void* renderContext);
};
}

// From src/Rendering/0x0046F570_Renderer_SOSMRenderFadedSpeedTrees_SOSMRenderFadedSpeedTrees.cpp
// FUNCTION: 0x0046F570
Renderer::SOSMRenderFadedSpeedTrees::SOSMRenderFadedSpeedTrees() : ISubmissionOperation((void*)2)
{
}

// From src/Rendering/0x0046F590_Renderer_SOSMRenderFadedSpeedTrees_Execute.cpp
// FUNCTION: 0x0046F590
void Renderer::SOSMRenderFadedSpeedTrees::Execute(void* objects)
{
    SpeedTree::DrawFadedInstances(GetViewState());
}
