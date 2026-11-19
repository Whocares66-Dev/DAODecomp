// Candidate for 0x00522BF0 GUI::GUIManager::PlaySound.

class SoundManager {
public:
    static SoundManager* Get();
    void PlayOneShot(void* eventName, int a, int b, int c);
};

namespace GUI {
class GUIManager {
public:
    void PlaySound(void* eventName);
};
}

// FUNCTION: 0x00522BF0
void GUI::GUIManager::PlaySound(void* eventName)
{
    SoundManager::Get()->PlayOneShot(eventName, 0, 0, 0);
}
