#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"

// the vectors' comparison is out of line (0x005E0100)
namespace std {
template<> bool operator==(const vector<SmartData::Attribute<ECBase::ECString>>& left, const vector<SmartData::Attribute<ECBase::ECString>>& right);
}

// FUNCTION: 0x005E0230 ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString>>::operator!=
template bool ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString>>::operator!=(const ECDynArray& other);
