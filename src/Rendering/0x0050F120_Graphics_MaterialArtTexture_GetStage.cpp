namespace Graphics {
class MaterialArtTexture {
public:
    char pad0[0x10];
    unsigned short unk10;
    unsigned short GetStage();
};
}
// FUNCTION: 0x0050F120
unsigned short Graphics::MaterialArtTexture::GetStage()
{
    return unk10;
}
