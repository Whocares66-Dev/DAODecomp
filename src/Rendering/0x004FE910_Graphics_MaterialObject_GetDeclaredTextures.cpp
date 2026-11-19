namespace Graphics {
class MaterialObject {
public:
    char pad0[0x10c];
    int unk10C;
    int* GetDeclaredTextures();
};
}
// FUNCTION: 0x004FE910
int* Graphics::MaterialObject::GetDeclaredTextures()
{
    return &unk10C;
}
