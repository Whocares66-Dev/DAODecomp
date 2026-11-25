class ModuleInfo;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x005D8420
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ModuleInfo*>>::GetMemberName(ECBase::ECDynArray<ModuleInfo*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
