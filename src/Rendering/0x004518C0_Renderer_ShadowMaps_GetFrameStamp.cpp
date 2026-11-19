// Candidate for 0x004518C0 Renderer::ShadowMaps::GetFrameStamp.

namespace Renderer {
namespace ShadowMaps {

extern int s_frameStamp;

// FUNCTION: 0x004518C0
void __cdecl GetFrameStamp(int* out)
{
    *out = 0;
    out[1] = s_frameStamp;
}

}
}
