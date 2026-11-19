namespace TexManager {

class TextureManager {
public:
    virtual ~TextureManager();
    static TextureManager* s_instance;
    static void DestroyInstance();
};

}

// FUNCTION: 0x00844F10
void TexManager::TextureManager::DestroyInstance()
{
    if (s_instance != 0) {
        delete s_instance;
        s_instance = 0;
    }
}
