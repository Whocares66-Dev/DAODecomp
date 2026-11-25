namespace GUI {

class GUIManager {
public:
    static GUIManager* Get();
    void PlaySound(void* eventName);
};

}
#include "GUI/GUISystem.h"
namespace GUI {


}

// FUNCTION: 0x00523A40
void GUI::GUISystem::PlaySound(void* eventName)
{
    GUIManager::Get()->PlaySound(eventName);
}
