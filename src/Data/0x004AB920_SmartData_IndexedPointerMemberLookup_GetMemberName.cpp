class PRCInstalledContent;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x004AB920
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent*>>::GetMemberName(ECBase::ECDynArray<PRCInstalledContent*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
