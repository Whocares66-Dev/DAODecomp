#include "GUI/GUICommunityFeatures.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x00624BA0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>>::GetMemberName(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
