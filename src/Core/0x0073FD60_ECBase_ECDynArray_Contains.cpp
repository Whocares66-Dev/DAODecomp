#include <vector>
#include <algorithm>
class AbilityInstance;
namespace SmartData { class PointerMemberLookup; class InternalStorage; class ObserverNotification; template<class T, class U, class V, class W> class Attribute { public: int data; bool operator==(const Attribute&) const; }; }
typedef SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Item;
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: bool Contains(const T& value); }; }
// FUNCTION: 0x0073FD60
bool ECBase::ECDynArray<Item>::Contains(const Item& value) { return std::find(begin(), end(), value) != end(); }
