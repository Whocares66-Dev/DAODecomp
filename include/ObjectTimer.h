#pragma once

class ObjectTimer
{
  public:
    ObjectTimer();
    ~ObjectTimer(); // 0x005BDCF0 (folded)
    void Update();
    int unk0; // +0x0 own, 1 files; also: int lastMilliseconds (structs.csv, 1
              // files)
    int unk4; // +0x4 own, 1 files; also: int lastDay (structs.csv, 1 files)
    int unk8; // +0x8 own, 1 files; also: int deltaMilliseconds (structs.csv, 1
              // files)
};
