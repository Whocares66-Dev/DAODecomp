#pragma once
// Drafted by tools/gen_headers.py for GUI::ChampionshipScoreboardEntry: verify
// and fix; every line is from what matched files prove. sizeof 0xA0
// (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

namespace GUI {
class ChampionshipScoreboardEntry : public SmartData::SmartObject {
public:
  // No user-declared destructor: the original's is implicit. Its body at
  // 0x0072C4E0 stores none of ChampionshipScoreboardEntry's vftables (vftable
  // 0x00B19588, _at_8 0x00B19578, _at_1c 0x00B1951C, _at_20 0x00B19504; stored
  // only by the constructor 0x0072C2D0), as only VC8's compiler-generated
  // destructor compiles; a user-declared one, even empty, re-stores all four.
  // (implicit) virtual ~ChampionshipScoreboardEntry();  // override slot 4,
  // scalar deleting destructor 0x0072C560 virtual
  // ~ChampionshipScoreboardEntry();  // override slot 2 of the table at +8,
  // 0x0072C4D0 (not declared: secondary table) virtual
  // ~ChampionshipScoreboardEntry();  // override slot 1 of the table at +28,
  // 0x0072C4B0 (not declared: secondary table) virtual
  // ~ChampionshipScoreboardEntry();  // override slot 0 of the table at +32,
  // 0x0072C4C0 (not declared: secondary table)
  ChampionshipScoreboardEntry(); // 0x0072C2D0

  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      field58; // +0x58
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
typedef char GUI__ChampionshipScoreboardEntry_off_field58
    [offsetof(GUI::ChampionshipScoreboardEntry, field58) == 0x58 ? 1 : -1];
typedef char GUI__ChampionshipScoreboardEntry_off_field80
    [offsetof(GUI::ChampionshipScoreboardEntry, field80) == 0x80 ? 1 : -1];
typedef char GUI__ChampionshipScoreboardEntry_off_field90
    [offsetof(GUI::ChampionshipScoreboardEntry, field90) == 0x90 ? 1 : -1];
typedef char GUI__ChampionshipScoreboardEntry_size
    [sizeof(GUI::ChampionshipScoreboardEntry) == 0xA0 ? 1 : -1];
