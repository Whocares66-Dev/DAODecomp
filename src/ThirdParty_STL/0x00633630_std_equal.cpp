#include <algorithm>
#include <vector>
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
typedef std::vector<AttrT>::const_iterator Iter;
template<> std::pair<const AttrT*, const AttrT*> std::_Mismatch<const AttrT*, const AttrT*, std::forward_iterator_tag>(const AttrT*, const AttrT*, const AttrT*, std::forward_iterator_tag, std::_Range_checked_iterator_tag);
// FUNCTION: 0x00633630 std::_Equal
template bool std::_Equal<const AttrT*, Iter>(const AttrT*, const AttrT*, Iter, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);

