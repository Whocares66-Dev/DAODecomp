namespace GUI { class GUIScreenshotInfo; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x00625000
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>>(other.value) {}
