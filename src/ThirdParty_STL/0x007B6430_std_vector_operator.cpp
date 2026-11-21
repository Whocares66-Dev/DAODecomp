#include <vector>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute {
 int d[4];
 ~Attribute();
 Attribute& operator=(const Attribute&);
 bool operator==(const Attribute& o) const { return d[0] == o.d[0]; }
 bool operator<(const Attribute& o) const { return d[0] < o.d[0]; }
};
}
typedef SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
// FUNCTION: 0x007B6430 std::vector<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator=
template class std::vector<Attr>;
