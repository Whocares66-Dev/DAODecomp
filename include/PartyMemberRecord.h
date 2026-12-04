#pragma once

class PartyMemberRecord
{
  public:
    PartyMemberRecord(unsigned int ownerId);
    int creatureId;     // +0x0
    int unk4;           // +0x4
    int unk8;           // +0x8
    float unkC;         // +0xC
    int unk10;          // +0x10
    int unk14;          // +0x14
    int unk18;          // +0x18
    int unk1C;          // +0x1C
    char pad_0020[0x8]; // +0x20 to the end, unproven
};
