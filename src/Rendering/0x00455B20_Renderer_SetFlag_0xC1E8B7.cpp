// Candidate for 0x00455B20 Renderer::SetFlag_0xC1E8B7. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {

extern unsigned char g_readCinematicsElements;

// FUNCTION: 0x00455B20
void __cdecl SetFlag_0xC1E8B7(unsigned char value)
{
    g_readCinematicsElements = value;
}

}
