// Candidate for 0x00A204C0 Renderer::ScaleformRenderer::LineStyleDisable. Check: python tools/daocheck.py <this file>
#include "Renderer/ScaleformRenderer/FillStyle.h"

namespace Renderer {

// The shared renderer declaration does not yet expose its line-style member.
// FUNCTION: 0x00A204C0
void __fastcall LineStyleDisable(ScaleformRenderer* renderer)
{
    reinterpret_cast<ScaleformRenderer::FillStyle*>(
        reinterpret_cast<char*>(renderer) + 0x384)->Disable();
}

}
