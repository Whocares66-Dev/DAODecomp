class Response;
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x0068ED40
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Response*>>::GetMemberName(ECBase::ECDynArray<Response*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
