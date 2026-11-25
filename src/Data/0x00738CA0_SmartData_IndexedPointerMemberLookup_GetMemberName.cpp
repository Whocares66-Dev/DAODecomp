namespace GUI { class AppearanceSliderGroup; }
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x00738CA0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>>::GetMemberName(ECBase::ECDynArray<GUI::AppearanceSliderGroup*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
