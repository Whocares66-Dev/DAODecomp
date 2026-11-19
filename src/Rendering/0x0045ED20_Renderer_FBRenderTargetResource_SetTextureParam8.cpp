// Candidate for 0x0045ED20 Renderer::FBRenderTargetResource::SetTextureParam8.

namespace Renderer {
class FBRenderTargetResource {
public:
    void SetTextureParam8(float value);
    int pad0[0x54 / 4];
    struct Data { float pad[2]; float unk8; };
    Data* unk54;
};
}

// FUNCTION: 0x0045ED20
void Renderer::FBRenderTargetResource::SetTextureParam8(float value)
{
    if (unk54) {
        unk54->unk8 = value;
    }
}
