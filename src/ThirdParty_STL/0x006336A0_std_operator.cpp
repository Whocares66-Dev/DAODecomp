#include <vector>
#include <algorithm>
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
 int unk00; int unk04[3];
 bool operator==(const Attribute& other) const;
};
}
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;
typedef std::vector<AttrT> Vec;
typedef Vec::const_iterator Iter;
template<> bool std::_Equal<const AttrT*, Iter>(const AttrT*, const AttrT*, Iter, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
// FUNCTION: 0x006336A0 std::operator==
template bool std::operator==<AttrT, std::allocator<AttrT> >(const Vec&, const Vec&);
