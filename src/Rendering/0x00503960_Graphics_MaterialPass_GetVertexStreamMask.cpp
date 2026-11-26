namespace Graphics {
class MaterialPass {
public:
    char pad0[0xe0];
    int unkE0;
    int* GetVertexStreamMask();
};
}
// FUNCTION: 0x00503960
int* Graphics::MaterialPass::GetVertexStreamMask()
{
    return &unkE0;
}
