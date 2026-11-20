#include <vector>
#include <algorithm>
class TlkString {};
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
 int unk00[13];
 bool operator==(const Attribute& other) const;
};
}
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;
typedef std::vector<AttrT>::const_iterator Iter;
namespace std {
template<> pair<const AttrT*, const AttrT*> _Mismatch<const AttrT*, const AttrT*, forward_iterator_tag>(const AttrT*, const AttrT*, const AttrT*, forward_iterator_tag, _Range_checked_iterator_tag);
}
// FUNCTION: 0x006F0EB0 std::_Equal
bool (*force_equal)(const AttrT*, const AttrT*, Iter, std::random_access_iterator_tag, std::_Range_checked_iterator_tag) = &std::_Equal<const AttrT*, Iter>;

