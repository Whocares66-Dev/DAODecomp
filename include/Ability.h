#pragma once
// Drafted by tools/gen_headers.py for Ability: verify and fix; every line is
// from what matched files prove.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class Ability : public SmartData::SmartObject {
public:
  virtual ~Ability(); // override slot 4, 0x0075B920
  // virtual ~Ability();  // override slot 2 of the table at +8, 0x0075AC50 (not
  // declared: secondary table) virtual ~Ability();  // override slot 1 of the
  // table at +28, 0x0075AC30 (not declared: secondary table) virtual
  // ~Ability();  // override slot 0 of the table at +32, 0x0075AC40 (not
  // declared: secondary table)
  Ability(); // 0x0075AD40

  SmartData::Attribute<unsigned int> abilityId; // +0x58
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m068; // +0x68
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m078; // +0x78
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m088; // +0x88
  SmartData::Attribute<bool, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m098; // +0x98
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m0A8; // +0xA8
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m0D0; // +0xD0
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m0F8; // +0xF8
  SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m108; // +0x108
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m118; // +0x118
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m128; // +0x128
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m138; // +0x138
  SmartData::Attribute<float, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m148; // +0x148
  SmartData::Attribute<Ability *, SmartData::PointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m158; // +0x158
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m168; // +0x168
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m178; // +0x178
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m188; // +0x188
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m198; // +0x198
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1A8;                       // +0x1A8
  SmartData::Attribute<int> type; // +0x1B8
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1C8; // +0x1C8
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1D8; // +0x1D8
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1E8; // +0x1E8
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      m1F8; // +0x1F8
};
typedef char
    Ability_off_abilityId[offsetof(Ability, abilityId) == 0x58 ? 1 : -1];
typedef char Ability_off_m068[offsetof(Ability, m068) == 0x68 ? 1 : -1];
typedef char Ability_off_m078[offsetof(Ability, m078) == 0x78 ? 1 : -1];
typedef char Ability_off_m088[offsetof(Ability, m088) == 0x88 ? 1 : -1];
typedef char Ability_off_m098[offsetof(Ability, m098) == 0x98 ? 1 : -1];
typedef char Ability_off_m0A8[offsetof(Ability, m0A8) == 0xA8 ? 1 : -1];
typedef char Ability_off_m0D0[offsetof(Ability, m0D0) == 0xD0 ? 1 : -1];
typedef char Ability_off_m0F8[offsetof(Ability, m0F8) == 0xF8 ? 1 : -1];
typedef char Ability_off_m108[offsetof(Ability, m108) == 0x108 ? 1 : -1];
typedef char Ability_off_m118[offsetof(Ability, m118) == 0x118 ? 1 : -1];
typedef char Ability_off_m128[offsetof(Ability, m128) == 0x128 ? 1 : -1];
typedef char Ability_off_m138[offsetof(Ability, m138) == 0x138 ? 1 : -1];
typedef char Ability_off_m148[offsetof(Ability, m148) == 0x148 ? 1 : -1];
typedef char Ability_off_m158[offsetof(Ability, m158) == 0x158 ? 1 : -1];
typedef char Ability_off_m168[offsetof(Ability, m168) == 0x168 ? 1 : -1];
typedef char Ability_off_m178[offsetof(Ability, m178) == 0x178 ? 1 : -1];
typedef char Ability_off_m188[offsetof(Ability, m188) == 0x188 ? 1 : -1];
typedef char Ability_off_m198[offsetof(Ability, m198) == 0x198 ? 1 : -1];
typedef char Ability_off_m1A8[offsetof(Ability, m1A8) == 0x1A8 ? 1 : -1];
typedef char Ability_off_type[offsetof(Ability, type) == 0x1B8 ? 1 : -1];
typedef char Ability_off_m1C8[offsetof(Ability, m1C8) == 0x1C8 ? 1 : -1];
typedef char Ability_off_m1D8[offsetof(Ability, m1D8) == 0x1D8 ? 1 : -1];
typedef char Ability_off_m1E8[offsetof(Ability, m1E8) == 0x1E8 ? 1 : -1];
typedef char Ability_off_m1F8[offsetof(Ability, m1F8) == 0x1F8 ? 1 : -1];
