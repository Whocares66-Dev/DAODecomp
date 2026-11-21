#include <vector>
#include <algorithm>
class TlkString;
namespace SmartData {
struct NoMemberLookup; struct InternalStorage; struct ObserverNotification;
template<class T, class M, class S, class N> struct Attribute { unsigned data[13]; bool operator==(const Attribute&) const; };
}
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x006F0F30 std::operator==
template bool std::operator==(const std::vector<Attr>&, const std::vector<Attr>&);
