#include <vector>
#include <algorithm>
namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class M, class S, class N> struct Attribute { unsigned data[10]; bool operator==(const Attribute&) const; };
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x005E0100 std::operator==
template bool std::operator==(const std::vector<Attr>&, const std::vector<Attr>&);
