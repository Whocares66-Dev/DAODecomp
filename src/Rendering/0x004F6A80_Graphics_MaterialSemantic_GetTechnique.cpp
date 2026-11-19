namespace Graphics {
class MaterialSemantic {
public:
    char pad0[0x24];
    int unk24;
    int GetTechnique();
};
}
// FUNCTION: 0x004F6A80
int Graphics::MaterialSemantic::GetTechnique()
{
    return unk24;
}
