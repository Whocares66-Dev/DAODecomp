#pragma once

#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{
class FeslUnknown_0041F960;

// Handler 9 in 0x00432E20: 0x10 bytes allocated at 0x00432FFB, table 0x00AE4DF0. It adds no members.
class FeslUnknown_004328C0 : public FeslUnknown_0041D430
{
  public:
    virtual ~FeslUnknown_004328C0();             // 0x004322C0 (scalar deleting, shared)
    virtual void OnActivate(int value);          // 0x00436800
    virtual void OnDeactivate(unsigned nextKey); // 0x00433870
    virtual void vf28(int value);                // 0x004328C0
    virtual void vf4C();                         // 0x00436370: calls FUN_004362D0
    virtual void vf50();                         // 0x00431E30

    void FUN_00435EC0(FeslUnknown_0041F960 *response, int unused); // 0x00435EC0
    void FUN_004362D0();                                           // 0x004362D0
};

typedef char FeslUnknown_004328C0_size[sizeof(FeslUnknown_004328C0) == 0x10 ? 1 : -1];
} // namespace Fesl
