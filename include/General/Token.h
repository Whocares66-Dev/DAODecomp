#pragma once

namespace General
{
class Token
{
  public:
    virtual ~Token()
    {
    } // slot 0, deleting destructor 0x005545D0
    unsigned int GetValue(unsigned int key);
};
} // namespace General
