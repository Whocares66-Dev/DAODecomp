#include "PCH/DataPCH.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x00631990
template <>
void *ObjectIDArrayMemberLookup<ECBase::ECDynArray<unsigned int> >::GetMemberName(ECBase::ECDynArray<unsigned int> *,
                                                                                  unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
