#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;

// 0x004365F0 uses this cursor to read the names list.
class FeslUnknown_00421A30
{
  public:
    FeslUnknown_00421A30 *FUN_00421A30(FeslUnknown_0041F960 *fields); // 0x00421A30
    bool FUN_00421A70(char *out, int size);                           // 0x00421A70

  private:
    FeslUnknown_0041F960 *owner;
    int index;
    int count;
};

} // namespace Fesl
