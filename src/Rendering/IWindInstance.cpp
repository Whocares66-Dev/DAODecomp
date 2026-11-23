#include "../../include/Graphics/IWindInstance.h"

// From src/Rendering/0x00A55EA0_Graphics_IWindInstance_IWindInstance.cpp
// FUNCTION: 0x00A55EA0 Graphics::IWindInstance::~IWindInstance

// Emit the inline destructor so this translation unit can check its original body.
#pragma inline_depth(0)
void dao_emit_IWindInstance_destructor(Graphics::IWindInstance* instance)
{
    instance->Graphics::IWindInstance::~IWindInstance();
}
#pragma inline_depth()
