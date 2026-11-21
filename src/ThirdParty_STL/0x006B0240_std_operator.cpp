#include <vector>
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class O> struct Attribute {
    int data[4];
    bool operator==(const Attribute&) const;
};
}
typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x006B0240 std::operator==
template bool std::operator==<Attr, std::allocator<Attr> >(const std::vector<Attr>&, const std::vector<Attr>&);
