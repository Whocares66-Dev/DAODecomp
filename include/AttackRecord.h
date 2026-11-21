#pragma once

class AttackRecord {
public:
    static void* __stdcall GetTarget(void* record);
    int unk0;  // +0x0 own, 1 files [type?]; also: int result (used, 1 files), ? result (used, 1 files)
    unsigned int targetId;  // +0x4 own, 1 files; also: int targetId (used, 1 files), ? targetId (used, 1 files)
    int effectId;  // +0x8 used, 1 files [thin]; also: ? effectId (used, 1 files), unsigned int effectId (structs.csv, 1 files)
};
