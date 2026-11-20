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

namespace ECBase { class ECString { int data[4]; }; }
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
class ObserverNotification { public: virtual ~ObserverNotification(); };
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public InternalStorage, public ObserverNotification {
public:
    Attribute(const Attribute&);
    virtual void FindMember();
    virtual ~Attribute();
    int unk08;
    int value[7];
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
template __declspec(noinline) void std::allocator<Attr>::destroy(Attr*);
// FUNCTION: 0x005DF1B0 std::_Uninit_fill_n<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
void* g_0_1 = (void*)(void(*)(Attr*,unsigned int,const Attr&,std::allocator<Attr>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Attr*,unsigned int,Attr,std::allocator<Attr> >;



