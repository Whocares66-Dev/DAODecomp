#pragma once
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"

namespace GUI
{
class DragData : public SmartData::SmartObject
{
  public:
    // The implicit destructor at 0x0060E6C0 leaves the four vftable pointers untouched.
    DragData(); // 0x0060DD80

    SmartData::Attribute<ECBase::ECString> dragImage;             // +0x58
    SmartData::Attribute<unsigned int> abilityID;                 // +0x80
    SmartData::Attribute<unsigned int> objectID;                  // +0x90
    SmartData::Attribute<ECBase::ECString> itemTag;               // +0xA0
    SmartData::Attribute<ECBase::ECString> refTemplate;           // +0xC8
    SmartData::Attribute<ECBase::ECString> dragSource;            // +0xF0
    SmartData::Attribute<ECBase::ECString> onPickupCallback;      // +0x118
    SmartData::Attribute<ECBase::ECString> onValidDropCallback;   // +0x140
    SmartData::Attribute<ECBase::ECString> onInvalidDropCallback; // +0x168
    SmartData::Attribute<ECBase::ECString> dragAbortAttribute;    // +0x190
    SmartData::Attribute<int> stackSize;                          // +0x1B8
    SmartData::Attribute<bool> infiniteStock;                     // +0x1C8
    SmartData::Attribute<bool> ownedByStore;                      // +0x1D8
    SmartData::Attribute<bool> ownedByBook;                       // +0x1E8
    SmartData::Attribute<bool> ownedByInventory;                  // +0x1F8
    SmartData::Attribute<bool> ownedByQuickbar;                   // +0x208
    SmartData::Attribute<bool> indestructible;                    // +0x218
};
} // namespace GUI
