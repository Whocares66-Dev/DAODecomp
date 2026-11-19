namespace Renderer {
struct FBTextureParam {
    int pad0[3];
    float value;
};
class FBRenderTargetResource {
public:
    void SetTextureParamC(float value);
    int pad0[0x54 / 4];
    FBTextureParam* unk54;
};
}

// FUNCTION: 0x0045ED40
void Renderer::FBRenderTargetResource::SetTextureParamC(float value)
{
    if (unk54 != 0) {
        unk54->value = value;
    }
}
