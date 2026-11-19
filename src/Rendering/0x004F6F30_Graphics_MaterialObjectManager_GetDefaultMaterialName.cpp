namespace Graphics {
class MaterialObjectManager {
public:
    int* GetDefaultMaterialName();
};
}
// FUNCTION: 0x004F6F30
int* Graphics::MaterialObjectManager::GetDefaultMaterialName()
{
    static int s_defaultMaterialName;
    return &s_defaultMaterialName;
}
