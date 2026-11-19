// Candidate for 0x005039B0 Graphics::MaterialPass::ResetFrameStat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialPass {
public:
    static int s_frameStat;
    static void ResetFrameStat();
};
}

// FUNCTION: 0x005039B0
void Graphics::MaterialPass::ResetFrameStat()
{
    s_frameStat = 0;
}
