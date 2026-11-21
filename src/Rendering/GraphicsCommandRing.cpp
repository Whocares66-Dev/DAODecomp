#include "../../include/Renderer/GraphicsCommandRing.h"

// From src/Rendering/0x00A1ECB0_Renderer_GraphicsCommandRing_SkipBytes.cpp
// FUNCTION: 0x00A1ECB0
void Renderer::GraphicsCommandRing::SkipBytes(unsigned int byteCount)
{
    unsigned int rem = byteCount & 3;
    int pad = 0;
    if (rem > 0) {
        pad = 4 - rem;
    }
    this->readCursor = (void*)((int)this->readCursor + pad + byteCount);
}
