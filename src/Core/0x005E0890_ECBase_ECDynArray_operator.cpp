#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"

// the vectors' comparison is out of line (0x005E0800)
namespace std {
template<> bool operator==(const vector<SmartData::Attribute<int>>& left, const vector<SmartData::Attribute<int>>& right);
}

// FUNCTION: 0x005E0890 ECBase::ECDynArray<SmartData::Attribute<int>>::operator==
template bool ECBase::ECDynArray<SmartData::Attribute<int>>::operator==(const ECDynArray& other);
