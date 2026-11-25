namespace GUI { class Ingredient; }
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x00726700
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Ingredient*>>::GetMemberName(ECBase::ECDynArray<GUI::Ingredient*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
