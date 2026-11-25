class AbilityGUIInfo;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x0062B840
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo*>>::GetMemberName(ECBase::ECDynArray<AbilityGUIInfo*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
