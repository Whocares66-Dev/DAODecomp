#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

using SmartData::Attribute;

template <>
inline __declspec(noinline) short SmartData::Attribute<short, SmartData::NoMemberLookup>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x006B0240 std::operator==<SmartData::Attribute<short>>
// FUNCTION: 0x006B02D0 ECBase::ECDynArray<Attribute<short> >::operator==
template bool ECBase::ECDynArray<Attribute<short> >::operator==(const ECBase::ECDynArray<Attribute<short> > &);

// FUNCTION: 0x006B02F0 ECBase::ECDynArray<Attribute<short> >::operator!=
template bool ECBase::ECDynArray<Attribute<short> >::operator!=(const ECBase::ECDynArray<Attribute<short> > &);

// FUNCTION: 0x006B1030 ECBase::ECDynArray<Attribute<short> >::ECDynArray
template ECBase::ECDynArray<Attribute<short> >::ECDynArray(const ECBase::ECDynArray<Attribute<short> > &);

// FUNCTION: 0x006B1090 ECBase::ECDynArray<Attribute<short> >::operator=
template ECBase::ECDynArray<Attribute<short> > &ECBase::ECDynArray<Attribute<short> >::operator=(
    const ECBase::ECDynArray<Attribute<short> > &);
