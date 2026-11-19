// Candidate for 0x004FD420 Graphics::SetForceSimplePixelShader. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern bool g_forceSimplePixelShader;

namespace Graphics {

// FUNCTION: 0x004FD420
void SetForceSimplePixelShader(bool enable)
{
    g_forceSimplePixelShader = enable;
}

}
