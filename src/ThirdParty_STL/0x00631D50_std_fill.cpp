#include <algorithm>
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Keep the verified observer vector separate from the compiler STL.
#define vector ObservableVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector

namespace SmartData {

class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:

    bool value;
    static __forceinline const Attribute* other_ptr(const Attribute* p) { return p; }
    __forceinline Attribute& operator=(const Attribute& other) { value = *(other_ptr(&other) ? &other_ptr(&other)->value : (const bool*)0); observers = (other_ptr(&other) ? static_cast<const Messages::Observable*>(&other) : 0)->observers; return *this; }
};
}
// FUNCTION: 0x00631D50 std::_Fill<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>
template void std::_Fill<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>(SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*, const SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>&);




