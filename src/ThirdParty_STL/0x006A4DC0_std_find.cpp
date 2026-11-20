#include <algorithm>
namespace SmartData { struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {}; template<class T,class L,class S,class N> class Attribute : public L { int d[4]; }; template<class T,class L,class S,class N> bool operator==(const L&, const void*); }
typedef SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Elem;
namespace std { template<> Elem* find<Elem*, Elem>(Elem* first, Elem* last, const Elem& value) { for (; first != last; ++first) if (SmartData::operator==<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>(*first, &value)) break; return first; } }
// FUNCTION: 0x006A4DC0 std::find<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>

