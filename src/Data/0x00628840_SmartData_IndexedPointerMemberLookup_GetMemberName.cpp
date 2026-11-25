class Alert;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x00628840
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert*>>::GetMemberName(ECBase::ECDynArray<Alert*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
