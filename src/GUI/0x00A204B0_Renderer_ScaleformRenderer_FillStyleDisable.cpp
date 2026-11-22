#include "Renderer/ScaleformRenderer/FillStyle.h"

namespace Renderer {

// The shared declaration covers the renderer prefix up to the fill-style state.
class ScaleformRendererFillState : public ScaleformRenderer {
public:
    unsigned char padding[0x30C - sizeof(ScaleformRenderer)];
    FillStyle fillStyle;

    void FillStyleDisable();
};

// FUNCTION: 0x00A204B0
void ScaleformRendererFillState::FillStyleDisable()
{
    fillStyle.Disable();
}

}
