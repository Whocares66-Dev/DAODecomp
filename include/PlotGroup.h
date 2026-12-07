#pragma once
// sizeof 0xE4 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include "TlkString.h"
#include <stddef.h>

class PlotGroup : public SmartData::SmartObject
{
  public:
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x006EC710 stores none of PlotGroup's vftables (vftable 0x00B13F58, _at_8
    // 0x00B13F48, _at_1c 0x00B13EEC, _at_20 0x00B13ED8; stored only by the
    // constructor 0x006EC420), as only VC8's compiler-generated destructor
    // compiles; a user-declared one, even empty, re-stores all four.
    // SmartObject's own vftable 0x00AFFC40 is stored by ~SmartObject 0x005C5B30,
    // so the bases are not novtable. (implicit) virtual ~PlotGroup();  //
    // override slot 4, scalar deleting destructor 0x006EC7B0 virtual
    // ~PlotGroup();  // override slot 2 of the table at +8, 0x006EC6E0 (not
    // declared: secondary table) virtual ~PlotGroup();  // override slot 1 of the
    // table at +28, 0x006EC6F0 (not declared: secondary table) virtual
    // ~PlotGroup();  // override slot 0 of the table at +32, 0x006EC700 (not
    // declared: secondary table)
    void AssignIdIfUnset();                  // 0x006EB5C0
    PlotGroup(ECBase::ECString *resRefIn, LocString *nameIn); // 0x006EC420

    SmartData::Attribute<ECBase::ECString> resRef;        // +0x58 structs.csv
    SmartData::Attribute<TlkString> name;                 // +0x80 structs.csv
    SmartData::Attribute<bool> expandedInCurrentQuests;   // +0xB4 structs.csv
    SmartData::Attribute<bool> expandedInCompletedQuests; // +0xC4 structs.csv
    SmartData::Attribute<unsigned short> priority;        // +0xD4 structs.csv
};
typedef char PlotGroup_off_resRef[offsetof(PlotGroup, resRef) == 0x58 ? 1 : -1];
typedef char PlotGroup_off_name[offsetof(PlotGroup, name) == 0x80 ? 1 : -1];
typedef char PlotGroup_off_expandedInCurrentQuests[offsetof(PlotGroup, expandedInCurrentQuests) == 0xB4 ? 1 : -1];
typedef char PlotGroup_off_expandedInCompletedQuests[offsetof(PlotGroup, expandedInCompletedQuests) == 0xC4 ? 1 : -1];
typedef char PlotGroup_off_priority[offsetof(PlotGroup, priority) == 0xD4 ? 1 : -1];
typedef char PlotGroup_size[sizeof(PlotGroup) == 0xE4 ? 1 : -1];
