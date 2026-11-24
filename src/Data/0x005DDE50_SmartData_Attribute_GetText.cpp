#include "ECBase/ECString.h"

class LocString { public: ECBase::ECString* GetText(); };
class TlkString {};
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    T* Get();
    ECBase::ECString GetText();
};
}
// FUNCTION: 0x005DDE50
template<> ECBase::ECString SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString result;
    result = *reinterpret_cast<LocString*>(Get())->GetText();
    return result;
}
