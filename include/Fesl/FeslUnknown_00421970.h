#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;

// 0x00433F90 uses this cursor to read errorContainer fields.
class FeslUnknown_00421970
{
  public:
    // 0x004346A0 builds one on the stack over a reply.
    explicit __forceinline FeslUnknown_00421970(FeslUnknown_0041F960 *reply)
    {
        index = 0;
        owner = reply;
    }
    bool FUN_00421970(char *name, int *error, int size); // 0x00421970

  private:
    FeslUnknown_0041F960 *owner;
    int index;
};

} // namespace Fesl
