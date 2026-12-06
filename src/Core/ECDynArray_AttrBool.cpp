#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

using SmartData::Attribute;

// FUNCTION: 0x006336A0 std::operator==<SmartData::Attribute<bool>>
// FUNCTION: 0x00633730 ECBase::ECDynArray<Attribute<bool> >::operator==
template bool ECBase::ECDynArray<Attribute<bool> >::operator==(const ECBase::ECDynArray<Attribute<bool> > &);

// FUNCTION: 0x00633750 ECBase::ECDynArray<Attribute<bool> >::operator!=
template bool ECBase::ECDynArray<Attribute<bool> >::operator!=(const ECBase::ECDynArray<Attribute<bool> > &);

// FUNCTION: 0x00633D90 ECBase::ECDynArray<Attribute<bool> >::ECDynArray
template ECBase::ECDynArray<Attribute<bool> >::ECDynArray(const ECBase::ECDynArray<Attribute<bool> > &);

// FUNCTION: 0x00633DF0 ECBase::ECDynArray<Attribute<bool> >::operator=
template ECBase::ECDynArray<Attribute<bool> > &ECBase::ECDynArray<Attribute<bool> >::operator=(
    const ECBase::ECDynArray<Attribute<bool> > &);
