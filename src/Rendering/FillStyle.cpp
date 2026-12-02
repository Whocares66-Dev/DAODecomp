#include "Renderer/ScaleformRenderer.h"
#include "Graphics/GraphicsDriver.h"
#include <string.h>

// From
// src/Rendering/0x00A1FFC0_Renderer_ScaleformRenderer_FillStyle_Disable.cpp
// FUNCTION: 0x00A1FFC0
void Renderer::ScaleformRenderer::FillStyle::Disable()
{
    mode = 0;
    texture.pTexture = 0;
}

// From
// src/Rendering/0x00A1FFD0_Renderer_ScaleformRenderer_FillStyle_SetCxform.cpp
// FUNCTION: 0x00A1FFD0
void Renderer::ScaleformRenderer::FillStyle::SetCxform(const Cxform *cx)
{
    memcpy(&cxform, cx, sizeof(Cxform));
    if (!(cxform.M_[0][1] > 1.0f) && !(cxform.M_[1][1] > 1.0f) && !(cxform.M_[2][1] > 1.0f) &&
        !(cxform.M_[3][1] > 1.0f))
    {
        hasCxformAdd = false;
        return;
    }
    hasCxformAdd = true;
}

// From
// src/Rendering/0x00A20600_Renderer_ScaleformRenderer_FillStyle_FillStyle.cpp
// FUNCTION: 0x00A20600
Renderer::ScaleformRenderer::FillStyle::FillStyle()
{
    mode = 0;
    gouraudType = GFill_Color;
    texture.pTexture = 0;
    texture2.pTexture = 0;
    hasCxformAdd = false;
}

// From
// src/Rendering/0x00A20630_Renderer_ScaleformRenderer_FillStyle_SetColor.cpp
// FUNCTION: 0x00A20630
void Renderer::ScaleformRenderer::FillStyle::SetColor(GColor c)
{
    mode = 1;
    color = c;
}
