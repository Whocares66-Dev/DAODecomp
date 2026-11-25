namespace GUI { class ChampionshipScoreboardEntry; }
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

// FUNCTION: 0x0072C810
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*> const& value) : InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>>(value) {}
