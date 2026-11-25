class ConversationRecord;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006EF120
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord*>>::GetMemberName(ECBase::ECDynArray<ConversationRecord*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
