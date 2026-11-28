#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;

// 0x00433F90 uses this cursor to read errorContainer fields.
class FeslUnknown_00421970
{
  public:
    bool FUN_00421970(char *name, int *error, int size); // 0x00421970

  private:
    FeslUnknown_0041F960 *owner;
    int index;
};

} // namespace Fesl
