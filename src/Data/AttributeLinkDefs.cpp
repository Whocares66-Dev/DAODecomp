#include "PCH/DataPCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/Attribute.h"
#include "SmartData/IAttribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"

// This array's write accessor shares the folded GetValueAddress body.
// FUNCTION: 0x00403C70
template <>
inline __declspec(noinline) ECBase::ECDynArray<unsigned int> *SmartData::Attribute<
    ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::GetValueAddressForChange()
{
    return &this->value;
}

extern __declspec(selectany) ECBase::ECDynArray<unsigned int> *(
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::*
        g_emitAttrUIntArrayGetValueAddressForChange)() =
    &SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::GetValueAddressForChange;
