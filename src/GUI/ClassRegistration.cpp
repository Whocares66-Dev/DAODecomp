#include "IGUISystem.h"
#include "GUI/GUIScene.h"
#include "FilteredGroupedItemView.h"

// FUNCTION: 0x007FB1B0
void FilteredGroupedItemView::RegisterClass()
{
    Messages::ClassInfo *info = StaticClassInfo();
    if (info->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}
