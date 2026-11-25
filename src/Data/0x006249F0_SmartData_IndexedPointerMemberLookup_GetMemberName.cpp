namespace GUI { class GUIScreenshotInfo; }
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006249F0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>>::GetMemberName(ECBase::ECDynArray<GUI::GUIScreenshotInfo*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
