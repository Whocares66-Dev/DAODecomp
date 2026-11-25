namespace GUI { class ChampionshipScoreboardEntry; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0072CBB0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>>(other.value) {}
