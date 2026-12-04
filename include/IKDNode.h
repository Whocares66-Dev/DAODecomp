#pragma once
// Drafted by tools/gen_headers.py for IKDNode: verify and fix; every line is
// from what matched files prove. sizeof 0x4 (structs.csv / matched files), 2
// virtual slots own, 0 overrides.
#include <stddef.h>

class IKDNode
{
  public:
    virtual ~IKDNode()
    {
    }                   // new slot 0, 0x0067A5C0
    virtual int vf04(); // new slot 1, 0x004CCAE0
};
typedef char IKDNode_size[sizeof(IKDNode) == 0x4 ? 1 : -1];
