namespace Graphics {
class MaterialPass {
public:
    char pad0[0x54];
    int unk54;
    int* GetStateBlockRef();
};
}
// FUNCTION: 0x00503950
int* Graphics::MaterialPass::GetStateBlockRef()
{
    return &unk54;
}
