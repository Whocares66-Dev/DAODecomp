#pragma once
// sizeof 0xA8 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/SmartObject.h"
#include <stddef.h>
class Ability;
class AbilityInstance;

class AbilityGUIInfo : public SmartData::SmartObject {
public:
  virtual ~AbilityGUIInfo(); // override slot 4, 0x0075BBF0
  // virtual ~AbilityGUIInfo();  // override slot 2 of the table at +8,
  // 0x0075AD30 (not declared: secondary table) virtual ~AbilityGUIInfo();  //
  // override slot 1 of the table at +28, 0x0075AD10 (not declared: secondary
  // table) virtual ~AbilityGUIInfo();  // override slot 0 of the table at +32,
  // 0x0075AD20 (not declared: secondary table)
  AbilityGUIInfo(); // 0x0075B940

  SmartData::Attribute<Ability *, SmartData::PointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr58; // +0x58
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr68; // +0x68
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr78; // +0x78
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr88; // +0x88
  SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr98; // +0x98
};
typedef char AbilityGUIInfo_off_attr58[offsetof(AbilityGUIInfo, attr58) == 0x58
                                           ? 1
                                           : -1];
typedef char AbilityGUIInfo_off_attr68[offsetof(AbilityGUIInfo, attr68) == 0x68
                                           ? 1
                                           : -1];
typedef char AbilityGUIInfo_off_attr78[offsetof(AbilityGUIInfo, attr78) == 0x78
                                           ? 1
                                           : -1];
typedef char AbilityGUIInfo_off_attr88[offsetof(AbilityGUIInfo, attr88) == 0x88
                                           ? 1
                                           : -1];
typedef char AbilityGUIInfo_off_attr98[offsetof(AbilityGUIInfo, attr98) == 0x98
                                           ? 1
                                           : -1];
typedef char AbilityGUIInfo_size[sizeof(AbilityGUIInfo) == 0xA8 ? 1 : -1];
