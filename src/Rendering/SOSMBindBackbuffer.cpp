#include "../../include/Renderer/SOSMBindBackbuffer.h"

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

namespace Renderer {
struct ShadowMaps {
    static void BindBackbuffer();
};
}

// From src/Rendering/0x0046F5E0_Renderer_SOSMBindBackbuffer_SOSMBindBackbuffer.cpp
// FUNCTION: 0x0046F5E0
Renderer::SOSMBindBackbuffer::SOSMBindBackbuffer() : ISubmissionOperation((void*)2)
{
}

// From src/Rendering/0x0046F600_Renderer_SOSMBindBackbuffer_Execute.cpp
// FUNCTION: 0x0046F600
void Renderer::SOSMBindBackbuffer::Execute(void* objects)
{
    Renderer::ShadowMaps::BindBackbuffer();
}
