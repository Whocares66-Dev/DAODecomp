class SoundManager {
public:
    SoundManager();
    char pad0[0x2D0];

    static void* s_instance;
    static void* Get();
};

// FUNCTION: 0x005B9020
void* SoundManager::Get()
{
    if (s_instance == 0) {
        s_instance = new SoundManager();
    }
    return s_instance;
}
