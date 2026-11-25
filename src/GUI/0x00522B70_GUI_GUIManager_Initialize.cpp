#include "GUI/GUIManager.h"

namespace GUI {
void RegisterMessageFactories();  // 0x00526430
}

// FUNCTION: 0x00522B70
bool GUI::GUIManager::Initialize()
{
    GUI::RegisterMessageFactories();
    this->RegisterClass();
    return true;
}
