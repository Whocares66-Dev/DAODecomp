// Candidate for 0x0045DD90 Renderer::FBRenderTargetResource::SetFormat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class FBRenderTargetResource {
public:
    void SetFormat(int format);
    int pad0[0xF];
    int unk3C;
    int pad1[3];
    int unk4C;
};
}

// FUNCTION: 0x0045DD90
void Renderer::FBRenderTargetResource::SetFormat(int format)
{
    unk4C |= 1;
    unk3C = format;
}
