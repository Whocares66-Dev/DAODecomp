#include "gfx/GRenderer.h"

// LTCG: the original keeps this in ecx across the call (call SetIdentity; mov eax, ecx): whole-program build.
// FUNCTION: 0x009791D0
GRenderer::Cxform::Cxform()
{
    SetIdentity();
}
