#include <vector>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class O> struct Attribute {
 int d[4];
 ~Attribute();
 Attribute& operator=(const Attribute& o) { d[0]=o.d[0]; d[1]=o.d[1]; d[2]=o.d[2]; d[3]=o.d[3]; return *this; }
 bool operator==(const Attribute& o) const { return d[0]==o.d[0]; }
 bool operator<(const Attribute& o) const { return d[0]<o.d[0]; }
};
}
// FUNCTION: 0x005E0F20 std::vector<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator=
template class std::vector<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >;
