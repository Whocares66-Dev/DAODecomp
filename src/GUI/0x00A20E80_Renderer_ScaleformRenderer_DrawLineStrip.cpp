#include "Renderer/ScaleformRenderer.h"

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
