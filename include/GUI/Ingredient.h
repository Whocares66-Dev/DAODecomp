#pragma once
// Drafted by tools/gen_headers.py for GUI::Ingredient: verify and fix; every
// line is from what matched files prove. sizeof 0x100 (structs.csv / matched
// files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <string>
#include <stddef.h>

namespace GUI {
class Ingredient : public SmartData::SmartObject {
public:
  // No user-declared destructor: the original's is implicit. Its body at
  // 0x00726200 stores none of Ingredient's vftables (vftable 0x00B18560, _at_8
  // 0x00B18550, _at_1c 0x00B184F4, _at_20 0x00B184E0; stored only by the
  // constructor 0x00725E70), as only VC8's compiler-generated destructor
  // compiles; a user-declared one, even empty, re-stores all four. (implicit)
  // virtual ~Ingredient();  // override slot 4, scalar deleting destructor
  // 0x007262B0 virtual ~Ingredient();  // override slot 2 of the table at +8,
  // 0x007261D0 (not declared: secondary table) virtual ~Ingredient();  //
  // override slot 1 of the table at +28, 0x007261E0 (not declared: secondary
  // table) virtual ~Ingredient();  // override slot 0 of the table at +32,
  // 0x007261F0 (not declared: secondary table)
  Ingredient(const std::wstring &name, int count); // 0x00725E70

  ECBase::ECString
      name58; // +0x58 (~Ingredient 0x00726200 destroys it with the pool string
              // destructor 0x004C0DB0, as Attribute<ECString> 0x00403310 does)
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr74; // +0x74
  SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attr9C; // +0x9C
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attrC4; // +0xC4
  SmartData::Attribute<int, SmartData::NoMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification>
      attrD4;              // +0xD4
  ECBase::ECString nameE4; // +0xE4 (destroyed by 0x004C0DB0)
};
} // namespace GUI
typedef char
    GUI__Ingredient_off_name58[offsetof(GUI::Ingredient, name58) == 0x58 ? 1
                                                                         : -1];
typedef char
    GUI__Ingredient_off_attr74[offsetof(GUI::Ingredient, attr74) == 0x74 ? 1
                                                                         : -1];
typedef char
    GUI__Ingredient_off_attr9C[offsetof(GUI::Ingredient, attr9C) == 0x9C ? 1
                                                                         : -1];
typedef char
    GUI__Ingredient_off_attrC4[offsetof(GUI::Ingredient, attrC4) == 0xC4 ? 1
                                                                         : -1];
typedef char
    GUI__Ingredient_off_attrD4[offsetof(GUI::Ingredient, attrD4) == 0xD4 ? 1
                                                                         : -1];
typedef char
    GUI__Ingredient_off_nameE4[offsetof(GUI::Ingredient, nameE4) == 0xE4 ? 1
                                                                         : -1];
typedef char GUI__Ingredient_size[sizeof(GUI::Ingredient) == 0x100 ? 1 : -1];
