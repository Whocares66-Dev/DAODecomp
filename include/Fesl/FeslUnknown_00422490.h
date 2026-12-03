#pragma once

namespace Fesl
{

// The node interface at 0x00AE1A0C is the base of the list node types.
class PoolNode
{
  public:
    virtual ~PoolNode() // 0x00422490 (scalar deleting)
    {
    }
    virtual void *GetValue() = 0;
    virtual void SetValue(const void *value) = 0;
    virtual void ReleaseValue() = 0;

    PoolNode *next; // +0x04
};

typedef char FeslUnknown_00422490Size[sizeof(PoolNode) == 8 ? 1 : -1];

} // namespace Fesl
