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

// From src/Rendering/0x00A20B30_Renderer_ScaleformRenderer_FillStyle_Apply.cpp
// FUNCTION: 0x00A20B30
void Renderer::ScaleformRenderer::FillStyle::Apply(ScaleformRenderer *r)
{
    r->ApplyBlendMode(r->blendMode);
    int uVar1;
    if (color.Channels.Alpha == 0xff && r->blendMode <= 1 && mode != 3)
    {
        uVar1 = 0;
    }
    else
    {
        uVar1 = 1;
    }
    r->driver->SetRenderState(0xb, uVar1);

    if (mode == 1)
    {
        r->SetPixelShader(1);
        r->ApplyColor(color);
        return;
    }
    if (mode == 2)
    {
        r->ApplyColor(color);
        r->ApplySampleMode(0, texture.SampleMode);
        const FillTexture *fill = &texture;
        if (texture.pTexture == 0)
        {
            r->SetPixelShader(0);
            return;
        }
        r->driver->SetRenderState(0xb, 1);
        if (r->blendMode == 3 || r->blendMode == 6)
        {
            r->SetPixelShader(3);
        }
        else
        {
            r->SetPixelShader(2);
        }
        r->ApplyCxform(&cxform);
        r->ApplyFillTexture(fill, 0);
    }
}

// From
// src/Rendering/0x00A20C20_Renderer_ScaleformRenderer_FillStyle_SetBitmap.cpp
// FUNCTION: 0x00A20C20
void Renderer::ScaleformRenderer::FillStyle::SetBitmap(const FillTexture *fill, const Cxform *cx)
{
    mode = 2;
    texture = *fill;
    color.Raw = 0xFFFFFFFF;
    SetCxform(cx);
}

// From
// src/Rendering/0x00A20C80_Renderer_ScaleformRenderer_FillStyle_SetGouraud.cpp
// FUNCTION: 0x00A20C80
void Renderer::ScaleformRenderer::FillStyle::SetGouraud(GouraudFillType type, const FillTexture *tex0,
                                                        const FillTexture *tex1, const FillTexture *tex2,
                                                        const Cxform *cx)
{
    if (!tex0 && !tex1 && !tex2)
    {
        SetCxform(cx);
        texture.pTexture = 0;
    }
    else
    {
        const FillTexture *t = tex0;
        if (!t)
            t = tex1;
        SetBitmap(t, cx);
        if (tex1)
            texture2 = *tex1;
    }
    gouraudType = type;
    mode = 3;
}
