#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"

using ECBase::ECString;
using SmartData::Attribute;

// FUNCTION: 0x005E1070 std::vector<Attribute<ECString> >::resize
template __declspec(noinline) void std::vector<Attribute<ECString> >::resize(size_type);

// FUNCTION: 0x005E1310 ECBase::ECDynArray<Attribute<ECString> >::ECDynArray
template ECBase::ECDynArray<Attribute<ECString> >::ECDynArray(const ECBase::ECDynArray<Attribute<ECString> > &);
