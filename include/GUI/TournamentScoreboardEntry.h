#pragma once
// Drafted by tools/gen_headers.py for GUI::TournamentScoreboardEntry: verify
// and fix; every line is from what matched files prove. sizeof 0xA0
// (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include <stddef.h>

namespace GUI {
class TournamentScoreboardEntry : public SmartData::SmartObject {
public:
  // Slot 4 (0x0072C560) calls the implicit destructor at 0x0072C4E0.
  // virtual ~TournamentScoreboardEntry();  // override slot 2 of the table at
  // +8, 0x0072C4D0 (not declared: secondary table) virtual
  // ~TournamentScoreboardEntry();  // override slot 1 of the table at +28,
  // 0x0072C4B0 (not declared: secondary table) virtual
  // ~TournamentScoreboardEntry();  // override slot 0 of the table at +32,
  // 0x0072C4C0 (not declared: secondary table)
  TournamentScoreboardEntry(); // 0x0072B750

  SmartData::Attribute<ECBase::ECString> field58; // +0x58
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      field80; // +0x80
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      field90; // +0x90
};
} // namespace GUI
typedef char GUI__TournamentScoreboardEntry_off_field58
    [offsetof(GUI::TournamentScoreboardEntry, field58) == 0x58 ? 1 : -1];
typedef char GUI__TournamentScoreboardEntry_off_field80
    [offsetof(GUI::TournamentScoreboardEntry, field80) == 0x80 ? 1 : -1];
typedef char GUI__TournamentScoreboardEntry_off_field90
    [offsetof(GUI::TournamentScoreboardEntry, field90) == 0x90 ? 1 : -1];
typedef char GUI__TournamentScoreboardEntry_size
    [sizeof(GUI::TournamentScoreboardEntry) == 0xA0 ? 1 : -1];
