namespace Graphics {
class MaterialSemantic {
public:
    char pad0[0x30];
    __int64 unk30;
    __int64 GetCategories();
};
}
// FUNCTION: 0x004F6A60
__int64 Graphics::MaterialSemantic::GetCategories()
{
    return unk30;
}
