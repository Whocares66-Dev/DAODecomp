class Tutorial;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006937A0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial*>>::GetMemberName(ECBase::ECDynArray<Tutorial*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
