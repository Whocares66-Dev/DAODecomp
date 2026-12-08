#pragma once
// PartyTacticEntry: one row of a party member's tactics table (condition,
// target, command), a SmartObject whose attributes are registered by name.
// sizeof 0x160 (structs.csv). The ECString members at +0x128 and +0x144 are the
// save strings (std::wstring bodies in the exe).
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <stddef.h>
namespace Gff4 { class BlockRef; }

namespace Gff4
{
class RootedFile;
}

class PartyTacticEntry : public SmartData::SmartObject
{
  public:
    PartyTacticEntry();                                           // 0x007AD310
    virtual ~PartyTacticEntry();                                  // slot 4, 0x007AD860 (body 0x007ACCA0)
    void Reset();                                                 // 0x007ABEC0
    void RefreshItem(bool flag);                                  // 0x007ACDF0 (ghidra_fixes signature:
                                                                  // __thiscall, one byte argument, ret 4)
    void ReadFromSave(Gff4::BlockRef *saveStruct);                          // 0x007ADD20
    void WriteToSave(Gff4::BlockRef *saveStruct);                           // 0x007AD880
    static unsigned int DefineSaveStruct(Gff4::RootedFile *file); // 0x007AF190

    SmartData::Attribute<bool> enabled;              // +0x58
    SmartData::Attribute<int> target;                // +0x68
    SmartData::Attribute<unsigned int> targetId;     // +0x78
    SmartData::Attribute<int> condition;             // +0x88
    SmartData::Attribute<unsigned int> conditionId;  // +0x98
    SmartData::Attribute<int> command;               // +0xA8
    SmartData::Attribute<int> commandParam;          // +0xB8
    SmartData::Attribute<unsigned int> commandItem;  // +0xC8
    SmartData::Attribute<ECBase::ECString> itemName; // +0xD8
    SmartData::Attribute<ECBase::ECString> itemIcon; // +0x100
    ECBase::ECString itemTag;                        // +0x128
    ECBase::ECString itemResRef;                     // +0x144
};
