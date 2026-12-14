#pragma once
// sizeof 0x4; 2 virtual slots of its own, 0 overrides.
#include <stddef.h>

class IKDNode
{
  public:
    virtual ~IKDNode()
    {
    }                   // new slot 0, 0x0067A5C0
    virtual int vf04(); // new slot 1, 0x004CCAE0
};
