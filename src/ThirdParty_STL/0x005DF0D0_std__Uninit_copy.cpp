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
namespace ECBase { class ECString {}; }
namespace SmartData {
class NoMemberLookup {};
class ObserverNotification { public: virtual ~ObserverNotification(); };
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
template<class T, class L, class S, class N> class Attribute;
class InternalStorage { public: InternalStorage(const Attribute<ECBase::ECString,NoMemberLookup,InternalStorage,ObserverNotification>&); };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public InternalStorage, public ObserverNotification { public: int unk08; int value[7]; Attribute(const Attribute&); virtual void FindMember(); virtual ~Attribute(); };
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
// FUNCTION: 0x005DF0D0 std::_Uninit_copy<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
template Attr* std::_Uninit_copy(Attr*,Attr*,Attr*,std::allocator<Attr>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag);
