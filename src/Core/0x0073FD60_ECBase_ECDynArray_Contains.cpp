#include <vector>
#include <algorithm>
#include "ECBase/ECDynArray.h"
class AbilityInstance;
namespace SmartData { class PointerMemberLookup; class InternalStorage; class ObserverNotification; template<class T, class U, class V, class W> class Attribute { public: int data; bool operator==(const Attribute&) const; }; }
typedef SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Item;
// FUNCTION: 0x0073FD60
bool ECBase::ECDynArray<Item>::Contains(const Item& value) { return std::find(begin(), end(), value) != end(); }
