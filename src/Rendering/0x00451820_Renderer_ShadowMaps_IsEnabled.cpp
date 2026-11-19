// Candidate for 0x00451820 Renderer::ShadowMaps::IsEnabled. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
namespace ShadowMaps {

extern unsigned int s_flags;

// FUNCTION: 0x00451820
bool __cdecl IsEnabled()
{
    unsigned char r = (unsigned char)((s_flags >> 1) & 1);
    return r;
}

}
}
