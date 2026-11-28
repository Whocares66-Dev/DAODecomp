#pragma once
#include "Fesl/FeslUnknown_0041CC30.h"

namespace Fesl
{

class FeslUnknown_00421610;

// TitleParameters constructs this 0x14-byte registration list at +0x1D8.
class FeslUnknown_0041F450 : public FeslUnknown_0041CC30
{
  public:
    virtual ~FeslUnknown_0041F450();               // 0x00429AF0 (scalar deleting)
    void FUN_0041F450();                           // 0x0041F450
    void FUN_0041F4A0(FeslUnknown_00421610 *node); // 0x0041F4A0
    void FUN_0041F530(FeslUnknown_00421610 *node); // 0x0041F530
    void FUN_0041F5C0();                           // 0x0041F5C0
    void FUN_0041F5E0();                           // 0x0041F5E0
    void FUN_0041F600();                           // 0x0041F600
    void FUN_0041F620();                           // 0x0041F620
    void Dump() const;                             // 0x0041F640
    void FUN_004241F0();                           // 0x004241F0
    void FUN_00424260();                           // 0x00424260
    void FUN_004242D0();                           // 0x004242D0
    void FUN_00424340();                           // 0x00424340
    void FUN_004243B0();                           // 0x004243B0

  private:
    FeslUnknown_00421610 *first;
    FeslUnknown_00421610 *last;
    FeslUnknown_00421610 *otherFirst;
    FeslUnknown_00421610 *otherLast;
};

typedef char FeslUnknown_0041F450_size[sizeof(FeslUnknown_0041F450) == 0x14 ? 1 : -1];

} // namespace Fesl
