#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
struct Guard {
    Guard() {}
    ~Guard();
};

namespace ECBase {
class ECString;
}





typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x005E3560 ECBase::ECDynArray<AttrT>::ECDynArray
template ECBase::ECDynArray<AttrT>::ECDynArray(unsigned int count);
