namespace Graphics {
class MaterialStateManager {
public:
    MaterialStateManager();
    ~MaterialStateManager();
    void BeginState(void* state);
    void ApplyState(void* state);
    void SetState(void* state);
    static MaterialStateManager* Get();
    int pad0[0x17C];
    unsigned char unk5F0;
};
}

// FUNCTION: 0x004FCB70
Graphics::MaterialStateManager* Graphics::MaterialStateManager::Get()
{
    static MaterialStateManager s_instance;
    return &s_instance;
}
