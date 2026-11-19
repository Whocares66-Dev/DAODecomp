namespace Graphics {

class MaterialManager {
public:
    MaterialManager();
    ~MaterialManager();
    int pad0[13];
    static MaterialManager* Get();
};

}

// FUNCTION: 0x004F8080
Graphics::MaterialManager* Graphics::MaterialManager::Get()
{
    static MaterialManager s_instance;
    return &s_instance;
}
