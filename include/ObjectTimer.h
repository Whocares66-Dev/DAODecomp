#pragma once

class ObjectTimer
{
  public:
    ObjectTimer();
    ~ObjectTimer(); // 0x005BDCF0 (folded)
    void Update();
    int lastMilliseconds;  // +0x0
    int lastDay;           // +0x4
    int deltaMilliseconds; // +0x8 (structs.csv)
};
