// Candidate for 0x004517C0 Renderer::ShadowMaps::RestoreTarget. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {

void __cdecl BindMainRenderTarget(unsigned char flag);

namespace ShadowMaps {

// FUNCTION: 0x004517C0
void __cdecl RestoreTarget()
{
    Renderer::BindMainRenderTarget(0);
}

}
}
