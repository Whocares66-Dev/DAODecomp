namespace GUI { class GeneralScoreboardEntry; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0072D6B0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>>(other.value) {}
