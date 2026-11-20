#include <vector>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute { int pad[4]; public: ~Attribute(); };
}
// FUNCTION: 0x007B5490 std::vector<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::_Ucopy
template class std::vector<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >;
