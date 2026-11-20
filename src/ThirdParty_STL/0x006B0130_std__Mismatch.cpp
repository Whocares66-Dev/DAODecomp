#include <algorithm>
namespace SmartData { class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {}; template<class T,class L,class S,class O> class Attribute { public: int data[4]; }; }
typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
namespace SmartData { bool operator==(const Attr& a, const Attr& b); }
// FUNCTION: 0x006B0130 std::_Mismatch<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*,SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*>
template std::pair<const Attr*, const Attr*> std::mismatch<const Attr*, const Attr*>(const Attr*, const Attr*, const Attr*);
