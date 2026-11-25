namespace GUI { class HighlightInfo; }
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x0060FCD0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo*>>::GetMemberName(ECBase::ECDynArray<GUI::HighlightInfo*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
