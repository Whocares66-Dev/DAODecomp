#pragma once
// sizeof 0xA0 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>

class PlotTip : public SmartData::SmartObject
{
  public:
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x006ECBA0 stores none of PlotTip's vftables (vftable 0x00B14018, _at_8
    // 0x00B14008, _at_1c 0x00B13FAC, _at_20 0x00B13F98; stored only by the
    // constructor 0x006EC9B0), as only VC8's compiler-generated destructor
    // compiles; a user-declared one, even empty, re-stores all four.
    // SmartObject's own vftable 0x00AFFC40 is stored by ~SmartObject 0x005C5B30,
    // so the bases are not novtable. (implicit) virtual ~PlotTip();  // override
    // slot 4, scalar deleting destructor 0x006ECC20 virtual ~PlotTip();  //
    // override slot 2 of the table at +8, 0x006ECB90 (not declared: secondary
    // table) virtual ~PlotTip();  // override slot 1 of the table at +28,
    // 0x006ECB70 (not declared: secondary table) virtual ~PlotTip();  // override
    // slot 0 of the table at +32, 0x006ECB80 (not declared: secondary table)
    PlotTip(ECBase::ECString *tip, unsigned int objectId, bool active); // 0x006EC9B0

    SmartData::Attribute<unsigned int, ObjectIDMemberLookup> object; // +0x58 structs.csv
    SmartData::Attribute<ECBase::ECString> tooltip;                  // +0x68 structs.csv
    SmartData::Attribute<bool> activeQuest;                          // +0x90 structs.csv
};
typedef char PlotTip_off_object[offsetof(PlotTip, object) == 0x58 ? 1 : -1];
typedef char PlotTip_off_tooltip[offsetof(PlotTip, tooltip) == 0x68 ? 1 : -1];
typedef char PlotTip_off_activeQuest[offsetof(PlotTip, activeQuest) == 0x90 ? 1 : -1];
typedef char PlotTip_size[sizeof(PlotTip) == 0xA0 ? 1 : -1];
