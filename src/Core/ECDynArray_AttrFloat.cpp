#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Thread.h"
#include "SmartData/Attribute.h"

using ECBase::ECDynArray;
using SmartData::Attribute;

// FUNCTION: 0x007B68C0 std::operator==<SmartData::Attribute<float>>
// FUNCTION: 0x007B6950 ECBase::ECDynArray<Attribute<float> >::operator==
template bool ECBase::ECDynArray<Attribute<float> >::operator==(const ECBase::ECDynArray<Attribute<float> > &);

// FUNCTION: 0x007B6970 ECBase::ECDynArray<Attribute<float> >::operator!=
template bool ECBase::ECDynArray<Attribute<float> >::operator!=(const ECBase::ECDynArray<Attribute<float> > &);

// FUNCTION: 0x007B6F20 ECBase::ECDynArray<Attribute<float> >::operator=
template ECBase::ECDynArray<Attribute<float> > &ECBase::ECDynArray<Attribute<float> >::operator=(
    const ECBase::ECDynArray<Attribute<float> > &);

// FUNCTION: 0x007B7440 ECBase::ECDynArray<Multithreading::Thread *>::DeleteAllVirtual
template void ECDynArray<Multithreading::Thread *>::DeleteAllVirtual(unsigned char);
