#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"

// Shared pointer-value getter at 0x0053CC40, called by GetFirstObjectMaterial.
template <> void *SmartData::Attribute<void *>::Get() const throw()
{
    return value;
}

// This array's write accessor shares the folded GetValueAddress body.
// FUNCTION: 0x00403C70
template <>
ECBase::ECDynArray<unsigned int> *SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                                                       ObjectIDArrayMemberLookup>::GetValueAddressForChange()
{
    return &this->value;
}
