#include "Renderer/ScaleformRenderer/FillStyle.h"

namespace Renderer {

// The verified renderer declaration ends at 0x2FC.
class ScaleformRendererBitmap : public ScaleformRenderer {
public:
    int pad2FC[4];
    FillStyle fillStyle;

    void FillStyleBitmap(const void* fill);
};

}

// FUNCTION: 0x00A20D20
void Renderer::ScaleformRendererBitmap::FillStyleBitmap(const void* fill)
{
    fillStyle.SetBitmap(fill, &pad3C[(0x20C - 0x3C) / sizeof(int)]);
}
