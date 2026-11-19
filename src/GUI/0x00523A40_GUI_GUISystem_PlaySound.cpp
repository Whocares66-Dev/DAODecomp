namespace GUI {

class GUIManager {
public:
    static GUIManager* Get();
    void PlaySound(void* eventName);
};

class GUISystem {
public:
    void PlaySound(void* eventName);
};

}

// FUNCTION: 0x00523A40
void GUI::GUISystem::PlaySound(void* eventName)
{
    GUIManager::Get()->PlaySound(eventName);
}
