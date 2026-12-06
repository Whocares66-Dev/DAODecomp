#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

using SmartData::Attribute;

template <> void std::vector<unsigned int>::push_back(const unsigned int &value);

// FUNCTION: 0x0076A2A0 ECBase::ECDynArray<Attribute<int> >::operator!=
template bool ECBase::ECDynArray<Attribute<int> >::operator!=(const ECBase::ECDynArray<Attribute<int> > &);

extern __declspec(selectany) int (ECBase::ECDynArray<unsigned int>::*const g_emit_UInt_FindOrAppend)(
    const unsigned int &) = &ECBase::ECDynArray<unsigned int>::FindOrAppend;

// FUNCTION: 0x0076B590 ECBase::ECDynArray<Attribute<unsigned int> >::ECDynArray
template ECBase::ECDynArray<Attribute<unsigned int> >::ECDynArray(unsigned int);
