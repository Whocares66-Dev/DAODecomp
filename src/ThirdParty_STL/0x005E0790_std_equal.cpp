#include <vector>
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute {
    int data[4];
    bool operator==(const Attribute& other) const;
};
}
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
namespace std { template<> pair<const Attr*, const Attr*> __cdecl _Mismatch<const Attr*, const Attr*, forward_iterator_tag>(const Attr*, const Attr*, const Attr*, forward_iterator_tag, _Range_checked_iterator_tag); }
// FUNCTION: 0x005E0790 std::_Equal
template bool std::_Equal<const Attr*, std::vector<Attr>::const_iterator>(const Attr*, const Attr*, std::vector<Attr>::const_iterator, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);

