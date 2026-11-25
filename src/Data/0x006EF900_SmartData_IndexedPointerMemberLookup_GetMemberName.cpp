class CodexEntry;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006EF900
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry*>>::GetMemberName(ECBase::ECDynArray<CodexEntry*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
