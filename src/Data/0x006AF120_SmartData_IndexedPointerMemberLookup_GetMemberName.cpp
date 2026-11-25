class EffectGUIInfo;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006AF120
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo*>>::GetMemberName(ECBase::ECDynArray<EffectGUIInfo*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
