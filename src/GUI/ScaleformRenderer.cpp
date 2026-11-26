#include "Renderer/ScaleformRenderer.h"

// From src/GUI/0x00A204B0_Renderer_ScaleformRenderer_FillStyleDisable.cpp
// FUNCTION: 0x00A204B0
void Renderer::ScaleformRenderer::FillStyleDisable()
{
    fillStyles[0].Disable();
}

// From src/GUI/0x00A204C0_Renderer_ScaleformRenderer_LineStyleDisable.cpp
// FUNCTION: 0x00A204C0
void Renderer::ScaleformRenderer::LineStyleDisable()
{
    fillStyles[1].Disable();
}

// From src/GUI/0x00A207A0_Renderer_ScaleformRenderer_LineStyleColor.cpp
// FUNCTION: 0x00A207A0
void Renderer::ScaleformRenderer::LineStyleColor(GColor color)
{
    fillStyles[1].SetColor(cxform.Transform(color));
}

// From src/GUI/0x00A20D20_Renderer_ScaleformRenderer_FillStyleBitmap.cpp
// FUNCTION: 0x00A20D20
void Renderer::ScaleformRenderer::FillStyleBitmap(const FillTexture* fill)
{
    fillStyles[0].SetBitmap(fill, &cxform);
}

// From src/GUI/0x00A20D40_Renderer_ScaleformRenderer_FillStyleGouraud.cpp
// FUNCTION: 0x00A20D40
void Renderer::ScaleformRenderer::FillStyleGouraud(
    GouraudFillType type, const FillTexture* tex0, const FillTexture* tex1, const FillTexture* tex2)
{
    fillStyles[0].SetGouraud(type, tex0, tex1, tex2, &cxform);
}

// From src/GUI/0x00A20E80_Renderer_ScaleformRenderer_DrawLineStrip.cpp
// FUNCTION: 0x00A20E80
void Renderer::ScaleformRenderer::DrawLineStrip(int baseVertexIndex, int lineCount)
{
    if (stream.unk8 != 0) {
        stream.unk20 = 0;
        SetVertexShader(0);
        fillStyles[1].Apply(this);
        ApplyMatrix(&matrix2);
        if (stream.UploadVertexRange(baseVertexIndex, lineCount + 1)) {
            stream.DrawLineStrip(lineCount);
            unk230 += lineCount;
            unk234 += 1;
            stream.unk2C = 0;
            stream.unk30 = 0;
        }
    }
}
