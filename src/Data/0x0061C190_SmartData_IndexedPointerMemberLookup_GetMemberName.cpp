class GUIISOEntry;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x0061C190
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUIISOEntry*>>::GetMemberName(ECBase::ECDynArray<GUIISOEntry*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
