#include "Renderer/Renderer.h"
#include "Graphics/GraphicsDriver.h"

// FUNCTION: 0x0045A9D0
bool Renderer::Renderer::IsFullScreen()
{
    const DisplaySettings* s = &static_cast<const DisplaySettings&>(device->GetDisplaySettings());
    return s->windowed == false;
}
