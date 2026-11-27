#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
namespace ECBase {
class Guard {
public:
    Guard() {}
    ~Guard();
    int pad;
};
}

// FUNCTION: 0x006B3E80 ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::ECDynArray
template ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::ECDynArray(unsigned int count);
