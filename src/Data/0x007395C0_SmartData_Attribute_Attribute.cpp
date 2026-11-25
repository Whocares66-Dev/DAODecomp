namespace GUI { class AppearanceSliderGroup; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x007395C0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUI::AppearanceSliderGroup*> const& value) : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>>(value) {}
