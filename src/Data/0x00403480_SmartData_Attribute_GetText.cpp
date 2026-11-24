#include "ECBase/ECString.h"

namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute {
public:
    ECBase::ECString* Get();
    ECBase::ECString GetText();
};
}
// FUNCTION: 0x00403480
template<> ECBase::ECString SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString result;
    result = *Get();
    return result;
}
