#pragma once
// sizeof 0xE8 (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <stddef.h>
namespace Gff4 { class RootedFile; }
namespace Gff4 { class BlockRef; }

class ArmyInfo : public SmartData::SmartObject
{
  public:
    virtual ~ArmyInfo(); // override slot 4, 0x006FCF10
    // virtual ~ArmyInfo();  // override slot 2 of the table at +8, 0x006FC670
    // (not declared: secondary table) virtual ~ArmyInfo();  // override slot 1 of
    // the table at +28, 0x006FC650 (not declared: secondary table) virtual
    // ~ArmyInfo();  // override slot 0 of the table at +32, 0x006FC660 (not
    // declared: secondary table)
    ArmyInfo(int armyId_, int actionSet_);  // 0x006FCBD0
    static unsigned int DefineSaveStruct(Gff4::RootedFile *a); // 0x006FDE00
    void ReadFromSave(Gff4::BlockRef *saveStruct);    // 0x006FD0B0
    void WriteToSave(Gff4::BlockRef *saveStruct);     // 0x006FC680

    unsigned int actionSet;                      // +0x58
    SmartData::Attribute<int> armyId;            // +0x5C structs.csv
    SmartData::Attribute<int> state;             // +0x6C structs.csv
    SmartData::Attribute<int> health;            // +0x7C structs.csv
    SmartData::Attribute<bool> updated;          // +0x8C structs.csv
    float cooldownTotal;                         // +0x9C
    SmartData::Attribute<float> cooldownTime;    // +0xA0 structs.csv
    SmartData::Attribute<float> cooldownPercent; // +0xB0 structs.csv
    int eventType;                               // +0xC0
    unsigned int eventSource;                    // +0xC4
    unsigned int eventTarget;                    // +0xC8
    ECBase::ECString eventString;                // +0xCC
};
