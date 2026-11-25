namespace GUI { class Recipe; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x007275C0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<GUI::Recipe*>>(other.value) {}
