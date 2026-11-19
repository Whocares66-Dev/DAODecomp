// Candidate for 0x0045DD80 Renderer::FBRenderTargetResource::InitFields. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class FBRenderTargetResource {
public:
    void InitFields();
    int pad0[0x4C / 4];
    int unk4C;
    int unk50;
    int unk54;
};
}

// FUNCTION: 0x0045DD80
void Renderer::FBRenderTargetResource::InitFields()
{
    unk4C = 0;
    unk50 = 0x1b;
    unk54 = 0;
}
