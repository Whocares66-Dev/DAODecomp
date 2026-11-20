#include <vector>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> { public: ~Attribute(); int pad[4]; };
}
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Elem;
// FUNCTION: 0x00631B00 std::vector<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::_Ucopy
template class std::vector<Elem>;
