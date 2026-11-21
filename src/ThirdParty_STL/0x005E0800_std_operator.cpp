#include <vector>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute { int data[4]; bool operator==(const Attribute&) const; };
}
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x005E0800 std::operator==
template bool std::operator==<Attr, std::allocator<Attr> >(const std::vector<Attr>&, const std::vector<Attr>&);
