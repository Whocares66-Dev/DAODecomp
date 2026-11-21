#include <vector>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class M, class S, class O> struct Attribute { int data[4]; bool operator==(const Attribute& other) const; };
}
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x007B68C0 std::operator==
template bool std::operator==<Attr, std::allocator<Attr> >(const std::vector<Attr>&, const std::vector<Attr>&);
