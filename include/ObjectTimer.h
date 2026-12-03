#pragma once

class ObjectTimer
{
  public:
    ObjectTimer();
    ~ObjectTimer(); // 0x005BDCF0 (folded)
    void Update();
    int lastMilliseconds; // +0x0
    int lastDay;          // +0x4
    int unk8;             // +0x8 own, 1 files; also: int deltaMilliseconds (structs.csv, 1
                          // files)
};
