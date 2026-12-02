#pragma once

#include "Fesl/FeslUnknown_0041D430.h"
#include "Fesl/FeslUnknown_00431D70.h"
#include <stddef.h>

namespace Fesl
{
class FeslUnknown_0041F960;

// Handler 10 in 0x00432E20: 0x4CC bytes allocated at 0x00433026, constructor 0x00432A00, table 0x00AE5228.
class FeslUnknown_00432A00 : public FeslUnknown_0041D430
{
  public:
    explicit FeslUnknown_00432A00(FeslUnknown_0042C430 *owner); // 0x00432A00
    virtual ~FeslUnknown_00432A00();                            // 0x00432A60 (scalar deleting)
    virtual void OnActivate(int value);                         // 0x00435FE0
    virtual void OnDeactivate(unsigned nextKey);                // 0x00431DF0
    virtual void vf2C(bool value);                              // 0x00432A90
    virtual void vf4C();                                        // 0x00435610
    virtual void vf50();                                        // 0x00432B00

    void FUN_00434530(FeslUnknown_0041F960 *response, int unused); // 0x00434530
    void FUN_00435560(const char *code);                           // 0x00435560

    FeslUnknown_00431D70 record; // +0x10, assigned by OnActivate (0x00435FE0) from a type-4 argument
};

typedef char FeslUnknown_00432A00_off_record[offsetof(FeslUnknown_00432A00, record) == 0x10 ? 1 : -1];
typedef char FeslUnknown_00432A00_size[sizeof(FeslUnknown_00432A00) == 0x4CC ? 1 : -1];
} // namespace Fesl
