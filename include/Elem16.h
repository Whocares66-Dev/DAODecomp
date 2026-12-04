#pragma once

#include <list>

class Elem16
{
  public:
    Elem16(const Elem16 &src);
    Elem16 &operator=(const Elem16 &other);
    std::list<int> list0; // +0x0
    int d;                // +0xC
                          // sizeof 16: the copy constructor 0x007D7B80 copies the list and the dword at
                          // +0xC and nothing else
};
