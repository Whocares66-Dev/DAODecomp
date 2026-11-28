#include "Renderer/SSShadowsEnabled.h"

namespace Renderer
{
namespace ShadowMaps
{
bool IsEnabled();
}
} // namespace Renderer

// From src/Rendering/0x0046F660_Renderer_SSShadowsEnabled_IsEnabled.cpp
// FUNCTION: 0x0046F660
bool Renderer::SSShadowsEnabled::IsEnabled()
{
    return Renderer::ShadowMaps::IsEnabled();
}

Renderer::SSShadowsEnabled *CreateSSShadowsEnabledForVerification()
{
    return new Renderer::SSShadowsEnabled;
}
