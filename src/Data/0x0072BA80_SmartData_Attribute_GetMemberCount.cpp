#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
namespace ECBase {
class PRCInstalledContent;

}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    unsigned int GetMemberCount();
    int unk04[3];
    int unk10;
    int unk14;
};
}

// FUNCTION: 0x0072BA80
template <>
unsigned int SmartData::Attribute<ECBase::ECDynArray<ECBase::PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    if (unk10 == 0) {
        return 0;
    }
    return (unk14 - unk10) >> 2;
}
