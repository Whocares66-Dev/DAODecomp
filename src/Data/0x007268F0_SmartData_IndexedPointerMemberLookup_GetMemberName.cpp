namespace GUI { class Recipe; }
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x007268F0
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe*>>::GetMemberName(ECBase::ECDynArray<GUI::Recipe*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
