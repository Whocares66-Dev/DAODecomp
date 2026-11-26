#include "../../include/Renderer/SOFBEffectEventTrigger.h"

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

// From src/Rendering/0x0046F420_Renderer_SOFBEffectEventTrigger_SOFBEffectEventTrigger.cpp
// FUNCTION: 0x0046F420
Renderer::SOFBEffectEventTrigger::SOFBEffectEventTrigger(int kind, int event)
    : ISubmissionOperation((void*)kind)
{
    this->unk0C = event;
}

// From src/Rendering/0x0046F440_Renderer_SOFBEffectEventTrigger_Execute.cpp
// FUNCTION: 0x0046F440
void Renderer::SOFBEffectEventTrigger::Execute(void* objects)
{
    ::Renderer::FrameBufferEffects::TriggerEvent(this->unk0C);
}
