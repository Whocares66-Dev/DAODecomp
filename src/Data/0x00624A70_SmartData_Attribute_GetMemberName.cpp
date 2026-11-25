#include "GUI/GUIScreenshotInfo.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x00624A70
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>>::GetMemberName(GetValueAddress(), key);
}
