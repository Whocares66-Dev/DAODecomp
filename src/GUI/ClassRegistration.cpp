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
