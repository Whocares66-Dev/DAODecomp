#pragma once

#include "Fesl/FeslDate.h"

namespace Fesl
{

// The date comparisons at 0x00422B60-0x00422BA0 use this range's flags and two
// bounds.
class FeslUnknown_0041DD20
{
  public:
    int FUN_0041DD20(const FeslDate *date) const; // 0x0041DD20

  private:
    unsigned char flags;
    char pad01[3];
    FeslDate lower;
    char pad0C[4];
    FeslDate upper;
};

} // namespace Fesl
