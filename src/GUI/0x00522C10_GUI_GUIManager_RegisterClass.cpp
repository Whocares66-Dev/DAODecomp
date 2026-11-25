#include "GUI/GUIManager.h"

// FUNCTION: 0x00522C10
int GUI::GUIManager::RegisterClass()
{
    Messages::ClassInfo* info = StaticClassInfo();
    if (info->id == -1) {
        return SmartData::SmartObject::RegisterClass();
    }
    return (int)info;
}
