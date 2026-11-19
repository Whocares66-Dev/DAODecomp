namespace Graphics {
class MaterialStateOverride {
public:
    int unk0;
    unsigned char IsIdle();
};
}
// FUNCTION: 0x004F25B0
unsigned char Graphics::MaterialStateOverride::IsIdle()
{
    return unk0 == 6;
}
