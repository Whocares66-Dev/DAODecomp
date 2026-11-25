class CodexGroup;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006EEF20
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexGroup*>>::GetMemberName(ECBase::ECDynArray<CodexGroup*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
