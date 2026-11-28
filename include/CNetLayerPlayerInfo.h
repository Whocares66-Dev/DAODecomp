#pragma once
#pragma push_macro("SendMessage")
#include "ECBase/ECString.h"
#pragma pop_macro("SendMessage")

class CNetLayerPlayerInfo
{
  public:
    ~CNetLayerPlayerInfo();
    void Clear();
    CNetLayerPlayerInfo();
    int inUse;              // +0x0 own, 4 files [type?]; also: int inUse (structs.csv, 1
                            // files)
    ECBase::ECString name4; // +0x4 own, 2 files; also: ECBase::ECString name4 (own, 1 files)
    int unk20;              // +0x20 own, 3 files
    int unk24;              // +0x24 own, 3 files; also: int windowIndex (used, 1 files),
                            // unsigned int windowIndex (structs.csv, 1 files)
    int unk28;              // +0x28 own, 3 files
    int unk2c;              // +0x2C own, 3 files
    ECBase::ECString str30; // +0x30 own, 2 files
    int unk4c;              // +0x4C own, 2 files
    int unk50;              // +0x50 own, 3 files
    int unk54;              // +0x54 own, 3 files
    int unk58;              // +0x58 own, 3 files
    int unk5c;              // +0x5C own, 3 files
    ECBase::ECString str60; // +0x60 own, 2 files; also: ECBase::ECString str60 (own, 1 files)
    ECBase::ECString str7c; // +0x7C own, 2 files; also: ECBase::ECString str7c (own, 1 files)
    ECBase::ECString str98; // +0x98 own, 2 files; also: ECBase::ECString str98 (own, 1 files)
    unsigned char unkB4;    // +0xB4 own, 3 files
    char pad_00B5[0x3];     // +0xB5 unproven
    int unkB8;              // +0xB8 own, 3 files
    ECBase::ECString strBC; // +0xBC own, 2 files
    ECBase::ECString strD8; // +0xD8 own, 2 files; also: ECBase::ECString strD8 (own, 1 files)
    int unkF4;              // +0xF4 own, 3 files
    int unkF8;              // +0xF8 own, 3 files
    unsigned short unkFC;   // +0xFC own, 3 files
    char pad_00FE[0x2];     // +0xFE to the end, unproven
};
