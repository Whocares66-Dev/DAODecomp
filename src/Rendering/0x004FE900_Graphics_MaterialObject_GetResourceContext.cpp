namespace Graphics {
class MaterialObject {
public:
    char pad0[0x70];
    int unk70;
    int GetResourceContext();
};
}
// FUNCTION: 0x004FE900
int Graphics::MaterialObject::GetResourceContext()
{
    return unk70;
}
