#pragma once
// sizeof 0x124 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include "Online/DatedRecord.h"
#include <string>
#include <stddef.h>

class Achievement {
public:

    ECBase::ECString name;  // +0x0
    char pad_001C[0x4];  // +0x1C nothing proves a field here
    int low;  // +0x20
    int high;  // +0x24
    int valid;  // +0x28
    int unk2C;  // +0x2C
    int count;  // +0x30
    Fesl::FeslDateTime date;  // +0x34
    char group[32];  // +0x40
    char pad_0060[0x74];  // +0x60 nothing proves a field here
    ECBase::ECString text;  // +0xD4
    char pad_00F0[0x1C];  // +0xF0 nothing proves a field here
    unsigned char unk10C;  // +0x10C
    unsigned char unk10D;  // +0x10D
    unsigned char unk10E;  // +0x10E
    unsigned char unk10F;  // +0x10F
    int unk110;  // +0x110
    int unk114;  // +0x114
    char pad_0118[0xC];  // +0x118 to the end, nothing proves a field
};
typedef char Achievement_off_name[offsetof(Achievement, name) == 0x0 ? 1 : -1];
typedef char Achievement_off_low[offsetof(Achievement, low) == 0x20 ? 1 : -1];
typedef char Achievement_off_high[offsetof(Achievement, high) == 0x24 ? 1 : -1];
typedef char Achievement_off_valid[offsetof(Achievement, valid) == 0x28 ? 1 : -1];
typedef char Achievement_off_unk2C[offsetof(Achievement, unk2C) == 0x2C ? 1 : -1];
typedef char Achievement_off_count[offsetof(Achievement, count) == 0x30 ? 1 : -1];
typedef char Achievement_off_date[offsetof(Achievement, date) == 0x34 ? 1 : -1];
typedef char Achievement_off_group[offsetof(Achievement, group) == 0x40 ? 1 : -1];
typedef char Achievement_off_text[offsetof(Achievement, text) == 0xD4 ? 1 : -1];
typedef char Achievement_off_unk10C[offsetof(Achievement, unk10C) == 0x10C ? 1 : -1];
typedef char Achievement_off_unk10D[offsetof(Achievement, unk10D) == 0x10D ? 1 : -1];
typedef char Achievement_off_unk10E[offsetof(Achievement, unk10E) == 0x10E ? 1 : -1];
typedef char Achievement_off_unk10F[offsetof(Achievement, unk10F) == 0x10F ? 1 : -1];
typedef char Achievement_off_unk110[offsetof(Achievement, unk110) == 0x110 ? 1 : -1];
typedef char Achievement_off_unk114[offsetof(Achievement, unk114) == 0x114 ? 1 : -1];
typedef char Achievement_size[sizeof(Achievement) == 0x124 ? 1 : -1];
