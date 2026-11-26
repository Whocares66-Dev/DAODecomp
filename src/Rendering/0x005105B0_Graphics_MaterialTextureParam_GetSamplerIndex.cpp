namespace Graphics {
class MaterialTextureParam {
public:
    char pad0[0x28];
    unsigned short unk28;
    unsigned short GetSamplerIndex();
};
}
// FUNCTION: 0x005105B0
unsigned short Graphics::MaterialTextureParam::GetSamplerIndex()
{
    return unk28;
}
