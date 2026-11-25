namespace GUI { class GeneralScoreboardEntry; }
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x0072D290
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>>::GetMemberName(ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
