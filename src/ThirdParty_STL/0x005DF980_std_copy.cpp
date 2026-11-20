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

namespace ECBase { class ECString; }
namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    ~Attribute();
    int pad[10];
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
namespace std { template<> Attr* _Copy_opt<Attr*, Attr*, forward_iterator_tag>(Attr*, Attr*, Attr*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag); }
// FUNCTION: 0x005DF980 std::_Copy_opt<SmartData::Attribute>
Attr* (*instantiate)(Attr*, Attr*, Attr*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag) = &std::_Copy_opt<Attr*, Attr*>;

