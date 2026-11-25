class AbilityInstance;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x0062B6B0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance*>>::GetMemberName(ECBase::ECDynArray<AbilityInstance*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
