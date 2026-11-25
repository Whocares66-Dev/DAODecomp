class ClassRank;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x006AEF60
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank*>>::GetMemberName(ECBase::ECDynArray<ClassRank*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
