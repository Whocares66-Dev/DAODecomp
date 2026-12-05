#include "PCH/DataPCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/Attribute.h"
#include "SmartData/IAttribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"

inline
    __declspec(noinline) ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > *
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                         SmartData::NamedMemberLookup>::GetValueAddress()
{
    return &this->value;
}

extern __declspec(selectany) ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                                               ECBase::ECHashParams<unsigned int> > *(
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                         SmartData::NamedMemberLookup>::*g_emitAttrNamedMemberMapGetValueAddress)() =
    &SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup>::GetValueAddress;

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
