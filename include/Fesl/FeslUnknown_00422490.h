#pragma once

namespace Fesl
{

// The node interface at 0x00AE1A0C is the base of the list node types.
class FeslUnknown_00422490
{
  public:
    virtual ~FeslUnknown_00422490() // 0x00422490 (scalar deleting)
    {
    }
    virtual void *GetValue() = 0;
    virtual void SetValue(const void *value) = 0;
    virtual void ReleaseValue() = 0;

    FeslUnknown_00422490 *next; // +0x04
};

typedef char FeslUnknown_00422490Size[sizeof(FeslUnknown_00422490) == 8 ? 1 : -1];

} // namespace Fesl
