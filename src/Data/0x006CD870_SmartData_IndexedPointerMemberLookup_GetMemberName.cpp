class SaveFileInfo;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006CD870
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<SaveFileInfo*>>::GetMemberName(ECBase::ECDynArray<SaveFileInfo*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
