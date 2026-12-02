#include "Renderer/ISubmissionSwitch.h"
#include "Renderer/SSShadowsEnabled.h"
#include "Renderer/SSFBEffectsEnabled.h"

// From src/Rendering/0x0046F680_Renderer_ISubmissionSwitch_Create.cpp
// FUNCTION: 0x0046F680
void *Renderer::ISubmissionSwitch::Create(int type)
{
    ISubmissionSwitch *result = 0;
    switch (type)
    {
    case 0:
        result = new SSShadowsEnabled();
        break;
    case 1:
        result = new SSFBEffectsEnabled();
        break;
    }
    return result;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool Renderer::ISubmissionSwitch::IsEnabled()
{
    return true;
}
