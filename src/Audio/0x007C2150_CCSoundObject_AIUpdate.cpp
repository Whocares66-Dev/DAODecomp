class SoundManager {
public:
    static void* Get();
};

class CCSoundObject {
public:
    char pad0[0x4A0];
    unsigned char active;       // +0x4A0
    unsigned char playingAsked; // +0x4A1
    unsigned char inWorld;      // +0x4A2
    void Play();
    void AIUpdate(float dt);
};

// FUNCTION: 0x007C2150
void CCSoundObject::AIUpdate(float dt)
{
    if (active != 0 && playingAsked == 0 && inWorld != 0) {
        void* sm = SoundManager::Get();
        if (*(int*)((char*)sm + 0x5c) != 9) {
            Play();
        }
    }
}
