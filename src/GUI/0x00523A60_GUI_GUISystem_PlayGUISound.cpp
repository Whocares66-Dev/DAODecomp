// Candidate for 0x00523A60 GUI::GUISystem::PlayGUISound. Check: python tools/daocheck.py <this file>

namespace GUI {

class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, void* column);
};

class GUISystem {
public:
    void PlayGUISound(int row, void* column);
};

}

// FUNCTION: 0x00523A60
void GUI::GUISystem::PlayGUISound(int row, void* column)
{
    GUI::GUIManager::Get()->PlayGUISound(row, column);
}
