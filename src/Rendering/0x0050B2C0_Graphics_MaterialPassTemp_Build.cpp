namespace Graphics {
class MaterialPassTemp {
public:
    int pad0[0x23];   // 0x00..0x8B
    int unk8C;        // 0x8C: selects effect path when nonzero
    void BuildPass();
    void BuildEffectPass();
    void Build();
};
}

// FUNCTION: 0x0050B2C0
void Graphics::MaterialPassTemp::Build()
{
    if (unk8C == 0) {
        BuildPass();
        return;
    }
    BuildEffectPass();
}
