#include "IGUISystem.h"
#include "GUI/GUIScene.h"
#include "FilteredGroupedItemView.h"

// FUNCTION: 0x00402C10
int IGUISystem::RegisterClass()
{
    int *p = (int *)StaticClassIdPtr();
    if (*p == -1)
    {
        return SmartData::SmartObject::RegisterClass();
    }
    return (int)p;
}

// FUNCTION: 0x0061C9B0
int GUI::GUIScene::RegisterClass()
{
    Messages::ClassInfo *info = static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)();
    if (info->id == -1)
    {
        return SmartObject::RegisterClass();
    }
    return reinterpret_cast<int>(info);
}

// FUNCTION: 0x007FB1B0
int FilteredGroupedItemView::RegisterClass()
{
    Messages::ClassInfo *info = StaticClassInfo();
    if (info->id == -1)
    {
        return SmartData::SmartObject::RegisterClass();
    }
    return reinterpret_cast<int>(info);
}
