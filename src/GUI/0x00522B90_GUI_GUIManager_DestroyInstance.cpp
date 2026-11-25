#include "GUI/GUIManager.h"

GUI::GUIManager* GUI::GUIManager::s_instance;

// FUNCTION: 0x00522B90
bool GUI::GUIManager::DestroyInstance()
{
    if (s_instance != 0) {
        delete s_instance;
    }
    s_instance = 0;
    return true;
}
