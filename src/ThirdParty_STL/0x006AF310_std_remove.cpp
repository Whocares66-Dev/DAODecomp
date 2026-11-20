#include <algorithm>
#include <vector>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute { int data[4]; bool operator==(const Attribute& other) const; Attribute& operator=(const Attribute& other); };
}
typedef SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
typedef std::vector<Attr>::iterator Iter;
// FUNCTION: 0x006AF310 std::remove
void* force_it = (void*)(Iter(*)(Iter,Iter,const Attr&))&std::remove<Iter,Attr>;
