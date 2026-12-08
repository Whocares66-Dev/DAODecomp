#pragma once

class PooledList;

// The handle to a pooled list: one pointer to the 12-byte list (head, tail, count), allocated by the constructor
// (0x0067A850).
class Container12
{
  public:
    Container12();
    ~Container12();
    PooledList *data; // +0x0
};
