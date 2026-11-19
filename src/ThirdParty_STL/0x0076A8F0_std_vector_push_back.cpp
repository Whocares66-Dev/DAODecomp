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

namespace SmartData { struct NoMemberLookup { int a; }; }
namespace SmartData { struct InternalStorage { int a; }; }
namespace SmartData { struct ObserverNotification { int a; }; }
namespace SmartData { template<class T0, class T1, class T2, class T3> struct Attribute; }
namespace SmartData { template<> struct Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> { int d[4];   bool operator==(const Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>& o) const { return d[0] == o.d[0]; } bool operator<(const Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0076A8F0 std::vector<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::push_back
template class std::vector<SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >;
