#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class PRCDownloadingContent;

// FUNCTION: 0x004ABB30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCDownloadingContent*> >::GetMemberName(GetValueAddress(), key);
}
