namespace Graphics {
class MaterialArtVector4f {
public:
    char pad0[0x14];
    int unk14;
    int* GetValuePointer();
};
}
// FUNCTION: 0x00920030
int* Graphics::MaterialArtVector4f::GetValuePointer()
{
    return &unk14;
}
