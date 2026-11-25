namespace GUI { class GeneralScoreboardEntry; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0072D3C0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUI::GeneralScoreboardEntry*> const& value) : InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>>(value) {}
