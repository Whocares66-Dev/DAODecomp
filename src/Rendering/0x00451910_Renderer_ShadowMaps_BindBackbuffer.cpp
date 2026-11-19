// Candidate for 0x00451910 Renderer::ShadowMaps::BindBackbuffer.

namespace Renderer {

void __cdecl BindMainRenderTarget(unsigned char flag);

namespace ShadowMaps {

extern unsigned char s_flags;

// FUNCTION: 0x00451910
void __cdecl BindBackbuffer()
{
    if ((s_flags & 3) != 0) {
        Renderer::BindMainRenderTarget(0);
    }
}

}
}
