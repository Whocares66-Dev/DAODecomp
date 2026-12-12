#pragma once
// sizeof 0xF8 (structs.csv / matched files), 0 virtual slots own, 3 overrides.
#include "GUI/GUIScene.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"

namespace GUI
{
class GUIItemUpgrade : public GUI::GUIScene
{
  public:
    virtual ~GUIItemUpgrade(); // override slot 4, 0x007301A0 (deleting destructor
                               // 0x00730260)
    virtual void OnShow();     // override slot 5, 0x00730280
    virtual void Close();      // override slot 6, 0x00730440
    GUIItemUpgrade();          // 0x00730490

    typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> ObjectIDArrayAttribute;
    ObjectIDArrayAttribute inactiveWeaponSetItems;  // +0xC0, InactiveWeaponSetItems
    ObjectIDArrayAttribute inactiveWeaponSetOwners; // +0xDC, InactiveWeaponSetOwners
};
} // namespace GUI
