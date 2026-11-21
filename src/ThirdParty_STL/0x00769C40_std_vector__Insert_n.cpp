#include <vector>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute;
template<> struct Attribute<int,NoMemberLookup,InternalStorage,ObserverNotification> {
 int a,b,c,d; Attribute(); Attribute(const Attribute&); ~Attribute(); Attribute& operator=(const Attribute& o) { if(this!=&o) { a=o.a; b=o.b; c=o.c; d=o.d; } return *this; } 
};
}
// Inserts copies of an attribute into the vector.
// FUNCTION: 0x00769C40 std::vector<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::_Insert_n
template class std::vector<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >;


