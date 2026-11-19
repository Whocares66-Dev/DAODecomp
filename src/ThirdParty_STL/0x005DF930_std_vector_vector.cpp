#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace ECBase { struct ECString { int a; }; }
namespace SmartData { struct NoMemberLookup { int a; }; }
namespace SmartData { struct InternalStorage { int a; }; }
namespace SmartData { struct ObserverNotification { int a; }; }
namespace SmartData { template<class T0, class T1, class T2, class T3> struct Attribute; }
namespace SmartData { template<> struct Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> { virtual void vf() {}  ~Attribute() {} bool operator==(const Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>& o) const { return true; } bool operator<(const Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>& o) const { return false; } };  }
// FUNCTION: 0x005DF930 std::vector<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::~vector
template class std::vector<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >;
