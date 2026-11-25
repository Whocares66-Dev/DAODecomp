#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x005E3540
template<> ECBase::ECDynArray<SmartData::Attribute<int> >& ECBase::ECDynArray<SmartData::Attribute<int> >::operator=(const ECDynArray& other)
{
    std::vector<SmartData::Attribute<int> >::operator=(other);
    return *this;
}
