#include "GUI/GUIManager.h"
#include "SoundManager.h"

namespace GUI {
void RegisterMessageFactories();  // 0x00526430
}

// From src/GUI/0x00522AD0_GUI_GUIManager_GetClassInfo.cpp
// FUNCTION: 0x00522AD0
Messages::ClassInfo* GUI::GUIManager::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x00522B70_GUI_GUIManager_Initialize.cpp
// FUNCTION: 0x00522B70
bool GUI::GUIManager::Initialize()
{
    GUI::RegisterMessageFactories();
    this->RegisterClass();
    return true;
}

// From src/GUI/0x00522BF0_GUI_GUIManager_PlaySound.cpp
// FUNCTION: 0x00522BF0
void GUI::GUIManager::PlaySound(void* eventName)
{
    SoundManager::Get()->PlayOneShot((ECBase::ECString *)(eventName), 0, 0, 0);
}

// From src/GUI/0x00522C10_GUI_GUIManager_RegisterClass.cpp
// FUNCTION: 0x00522C10
int GUI::GUIManager::RegisterClass()
{
    Messages::ClassInfo* info = StaticClassInfo();
    if (info->id == -1) {
        return SmartData::SmartObject::RegisterClass();
    }
    return (int)info;
}
