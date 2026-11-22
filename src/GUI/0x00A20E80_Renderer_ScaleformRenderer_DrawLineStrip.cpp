// The shared header describes only part of ScaleformRenderer's interface.
// Supply the missing nonvirtual declarations without changing its layout.
#define SetPixelShader(indexDecl) SetPixelShader(indexDecl); \
    void SetVertexShader(int index); \
    void ApplyMatrix(void* matrix); \
    void DrawLineStrip(int baseVertexIndex, int lineCount)
#include "Renderer/ScaleformRenderer/FillStyle.h"
#undef SetPixelShader

namespace Renderer {
class GDynamicVertexStream {
public:
    bool UploadVertexRange(int firstVertex, int count);
    void DrawLineStrip(int lineCount);
};
}

// FUNCTION: 0x00A20E80
void Renderer::ScaleformRenderer::DrawLineStrip(int baseVertexIndex, int lineCount)
{
    char* base = reinterpret_cast<char*>(this);
    if (*reinterpret_cast<int*>(base + 0x244) != 0) {
        *reinterpret_cast<int*>(base + 0x25C) = 0;
        SetVertexShader(0);
        reinterpret_cast<FillStyle*>(base + 0x384)->Apply(this);
        ApplyMatrix(base + 0x1F4);
        GDynamicVertexStream* s = reinterpret_cast<GDynamicVertexStream*>(base + 0x23C);
        if (s->UploadVertexRange(baseVertexIndex, lineCount + 1)) {
            s->DrawLineStrip(lineCount);
            *reinterpret_cast<int*>(base + 0x230) += lineCount;
            *reinterpret_cast<int*>(base + 0x234) += 1;
            *reinterpret_cast<int*>(base + 0x268) = 0;
            *reinterpret_cast<int*>(base + 0x26C) = 0;
        }
    }
}
