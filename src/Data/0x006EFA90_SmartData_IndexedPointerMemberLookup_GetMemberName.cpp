class ConversationLine;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006EFA90
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationLine*>>::GetMemberName(ECBase::ECDynArray<ConversationLine*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
