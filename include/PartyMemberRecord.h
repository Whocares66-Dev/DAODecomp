#pragma once

class PartyMemberRecord
{
  public:
    PartyMemberRecord(unsigned int ownerId);
    int creatureId;     // +0x0 own, 1 files [type?]; also: ObjectId creatureId
                        // (structs.csv, 1 files)
    int unk4;           // +0x4 own, 1 files
    int unk8;           // +0x8 own, 1 files
    float unkC;         // +0xC own, 1 files
    int unk10;          // +0x10 own, 1 files
    int unk14;          // +0x14 own, 1 files
    int unk18;          // +0x18 own, 1 files
    int unk1C;          // +0x1C own, 1 files
    char pad_0020[0x8]; // +0x20 to the end, unproven
};
