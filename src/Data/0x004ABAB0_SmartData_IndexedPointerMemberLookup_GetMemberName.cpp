class PRCDownloadingContent;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x004ABAB0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCDownloadingContent*>>::GetMemberName(ECBase::ECDynArray<PRCDownloadingContent*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
