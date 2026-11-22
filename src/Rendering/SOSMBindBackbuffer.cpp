#include "../../include/Renderer/SOSMBindBackbuffer.h"

Renderer::ISubmissionOperation::ISubmissionOperation(int k) : kind(k) {}

namespace Renderer {
struct ShadowMaps {
    static void BindBackbuffer();
};
}

// From src/Rendering/0x0046F5E0_Renderer_SOSMBindBackbuffer_SOSMBindBackbuffer.cpp
// FUNCTION: 0x0046F5E0
Renderer::SOSMBindBackbuffer::SOSMBindBackbuffer() : ISubmissionOperation(2)
{
}

// From src/Rendering/0x0046F600_Renderer_SOSMBindBackbuffer_Execute.cpp
// FUNCTION: 0x0046F600
void Renderer::SOSMBindBackbuffer::Execute(void* objects)
{
    Renderer::ShadowMaps::BindBackbuffer();
}
