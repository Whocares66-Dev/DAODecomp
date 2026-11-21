#pragma once

class GameModeData {
public:
    virtual void Slot0();
    virtual void Slot1(int flags);
};

class GameModeRequest {
public:
    void FreeData();
    char unk0[12];  // +0x0 own, 1 files [type?]; also: int mode (used, 3 files), ? mode (used, 1 files), int32 mode (structs.csv, 1 files); overlapped by weaker: int filedInMode +0x4, int force +0x8
    GameModeData* data;  // +0xC own, 2 files; also: void* data (used, 2 files), ? data (used, 1 files)
};
