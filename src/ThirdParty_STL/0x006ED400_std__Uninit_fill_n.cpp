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

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
}
struct TlkString {};
namespace SmartData {
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int data[13];
    Attribute(const Attribute& other);
    ~Attribute();
};
}
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
namespace std { template<> void allocator<Attr>::destroy(Attr*); }
using SmartData::Attribute;
using SmartData::NoMemberLookup;
using SmartData::InternalStorage;
using SmartData::ObserverNotification;
// FUNCTION: 0x006ED400 std::_Uninit_fill_n<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
void* g_0_1 = (void*)(void(*)(Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>*, unsigned int, const Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>&, std::allocator<Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>*, unsigned int, Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>, std::allocator<Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>>>;
