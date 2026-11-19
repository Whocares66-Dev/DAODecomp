namespace Graphics {
class MaterialArtFloat {
public:
    char pad0[0x18];
    float unk18;
    float GetMax();
};
}
// FUNCTION: 0x0050F1E0
float Graphics::MaterialArtFloat::GetMax()
{
    return unk18;
}
