#pragma once

#include "Fesl/FeslUnknown_0042C430.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/FeslUnknown_00433210.h"

class ServiceHubImpl;

namespace Fesl
{
class FeslUnknown_00435070;

// 0x00435190 constructs the dispatcher, the +0x2C listener base and the
// +0x30 callback list. 0x00435AA0 allocates 0x1B8 bytes for this object.
class FeslUnknown_00431AA0 : public FeslUnknown_0042C430, public FeslUnknown_0041D440
{
  public:
    virtual ~FeslUnknown_00431AA0();                  // 0x00435250
    virtual void FUN_0042C430(unsigned key, int arg); // 0x00431AA0
    virtual void vf04(int value);                     // 0x00433C50 (slot 1 of 0x00AE54A4)
    FeslUnknown_00433210 listeners;
    FeslUnknown_00433210 *overrideListeners;
    int unk74;
    int unk78;
    FeslUnknown_00435070 *session; // +0x7C, 0x930 bytes built by 0x00435070
    ::ServiceHubImpl *hub;         // +0x80, the first constructor argument (DAT_00C1D9E4 from 0x004310B0)
    char pad84[0x134];
};
typedef char ConnectionDispatcherOffset[offsetof(FeslUnknown_00431AA0, listeners) == 0x30 ? 1 : -1];
typedef char ConnectionDispatcherSize[sizeof(FeslUnknown_00431AA0) == 0x1B8 ? 1 : -1];
} // namespace Fesl
