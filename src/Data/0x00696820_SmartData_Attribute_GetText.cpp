#include "ECBase/ECString.h"
#include "SmartData/ObserverNotification.h"

namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ECBase::ECString* Get();
    ECBase::ECString GetText();
    
};
}

// FUNCTION: 0x00696820
template<> ECBase::ECString SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString result;
    result = *Get();
    return result;
}
