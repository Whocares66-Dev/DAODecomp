// Candidate for 0x0045DDA0 Renderer::FBRenderTargetResource::SetDepthFormat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class FBRenderTargetResource {
public:
    int pad0[0x4C / 4];
    int unk4C;
    int unk50;
    void SetDepthFormat(int format);
};
}

// FUNCTION: 0x0045DDA0
void Renderer::FBRenderTargetResource::SetDepthFormat(int format)
{
    unk4C |= 2;
    unk50 = format;
}
