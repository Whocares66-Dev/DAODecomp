namespace GUI { class AppearanceSliderGroup; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x007398D0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>>(other.value) {}
