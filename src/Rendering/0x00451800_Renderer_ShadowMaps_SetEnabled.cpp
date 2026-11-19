// Candidate for 0x00451800 Renderer::ShadowMaps::SetEnabled.

namespace Renderer {
namespace ShadowMaps {

extern unsigned int s_flags;

// FUNCTION: 0x00451800
void __cdecl SetEnabled(unsigned char enabled)
{
    if (enabled != 0) {
        s_flags = s_flags | 2;
        return;
    }
    s_flags = s_flags & 0xfffffffd;
    return;
}

}
}
