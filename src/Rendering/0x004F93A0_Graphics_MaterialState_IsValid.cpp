namespace Graphics {
class MaterialState {
public:
    char pad0[0x24];
    bool unk24;
    bool IsValid();
};
}
// FUNCTION: 0x004F93A0
bool Graphics::MaterialState::IsValid()
{
    return unk24;
}
