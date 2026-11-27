#include "FilteredGroupedItemView.h"
#include "SmartData/SmartObject.h"
#include <new>

// FUNCTION: 0x007FB1A0
Messages::ClassInfo* FilteredGroupedItemView::GetClassInfo()
{
    return (Messages::ClassInfo*)(StaticClassInfo());
}

// FUNCTION: 0x007FBB20
SmartData::SmartObject* FilteredGroupedItemView::Clone()
{
    return (SmartData::SmartObject*)(new FilteredGroupedItemView(*this));
}
