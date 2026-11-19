// Candidate for 0x00456260 Renderer::ClearAuxRenderTargets.

namespace Renderer {

void __cdecl SetRenderTarget(void* view, unsigned int slot);

void __cdecl ClearAuxRenderTargets(void);

// FUNCTION: 0x00456260
void __cdecl ClearAuxRenderTargets(void)
{
    unsigned int slot = 1;
    do {
        SetRenderTarget(0, slot);
        slot = slot + 1;
    } while (slot < 5);
}

}
