namespace Graphics {
class MaterialEffectPass {
public:
    char pad0[0x64];
    bool unk64;
    bool Validate();
};
}
// FUNCTION: 0x00503970
bool Graphics::MaterialEffectPass::Validate()
{
    return unk64;
}
