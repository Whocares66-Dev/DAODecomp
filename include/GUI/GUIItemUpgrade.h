#pragma once
// sizeof 0xF8 (structs.csv / matched files), 0 virtual slots own, 3 overrides.
#include "GUI/GUIScene.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include <stddef.h>

namespace GUI {
class GUIItemUpgrade : public GUI::GUIScene {
public:
  virtual ~GUIItemUpgrade(); // override slot 4, 0x007301A0 (deleting destructor
                             // 0x00730260)
  virtual void OnShow();     // override slot 5, 0x00730280
  virtual void Close();      // override slot 6, 0x00730440
  // virtual ~GUIItemUpgrade();  // override slot 2 of the table at +8,
  // 0x00730250 (not declared: secondary table) virtual ~GUIItemUpgrade();  //
  // override slot 1 of the table at +28, 0x00730230 (not declared: secondary
  // table) virtual ~GUIItemUpgrade();  // override slot 0 of the table at +32,
  // 0x00730240 (not declared: secondary table)
  GUIItemUpgrade(); // 0x00730490

  typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                               ObjectIDArrayMemberLookup>
      ObjectIDArrayAttribute;
  ObjectIDArrayAttribute GUIItemUpgrade_data; // +0xC0, InactiveWeaponSetItems
  ObjectIDArrayAttribute attrDC;              // +0xDC, InactiveWeaponSetOwners
};
} // namespace GUI
typedef char GUI__GUIItemUpgrade_off_GUIItemUpgrade_data
    [offsetof(GUI::GUIItemUpgrade, GUIItemUpgrade_data) == 0xC0 ? 1 : -1];
typedef char GUI__GUIItemUpgrade_off_attrDC
    [offsetof(GUI::GUIItemUpgrade, attrDC) == 0xDC ? 1 : -1];
typedef char
    GUI__GUIItemUpgrade_size[sizeof(GUI::GUIItemUpgrade) == 0xF8 ? 1 : -1];
