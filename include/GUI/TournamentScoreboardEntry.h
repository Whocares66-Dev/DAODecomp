#pragma once
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

namespace GUI
{
class TournamentScoreboardEntry : public SmartData::SmartObject
{
  public:
    // VC8 folds the implicit destructor with ChampionshipScoreboardEntry
    // at 0x0072C4E0. The deleting destructor in slot 4 is 0x0072C560.
    TournamentScoreboardEntry(); // 0x0072B750

    SmartData::Attribute<ECBase::ECString> name; // +0x58
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        defeated; // +0x80
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        isPlayer; // +0x90
};
} // namespace GUI
