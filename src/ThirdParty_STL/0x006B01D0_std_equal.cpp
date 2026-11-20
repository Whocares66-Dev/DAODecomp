#include <vector>
#include <algorithm>
namespace SmartData { class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {}; template<class T,class L,class S,class O> class Attribute { public: int data[4]; }; }
typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
namespace SmartData { bool operator==(const Attr& a, const Attr& b); }
typedef std::vector<Attr>::const_iterator Iter;
// FUNCTION: 0x006B01D0 std::_Equal
template bool std::_Equal<const Attr*, Iter>(const Attr*, const Attr*, Iter, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
