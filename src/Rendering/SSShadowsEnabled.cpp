#include "../../include/Renderer/SSShadowsEnabled.h"

namespace Renderer {
namespace ShadowMaps {
int IsEnabled();
}
}

// From src/Rendering/0x0046F660_Renderer_SSShadowsEnabled_IsEnabled.cpp
// FUNCTION: 0x0046F660
int Renderer::SSShadowsEnabled::IsEnabled()
{
    return Renderer::ShadowMaps::IsEnabled();
}

Renderer::SSShadowsEnabled* CreateSSShadowsEnabledForVerification()
{
    return new Renderer::SSShadowsEnabled;
}
