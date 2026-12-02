#pragma once

#include "Fesl/FeslUnknown_004311C0.h"

namespace Fesl
{
class FeslUnknown_00431710;

// The abstract handler between FeslUnknown_004311C0 and the handlers registered in 0x00432E20. Its own
// vftable is not in the executable (never instantiated); every handler table (0x00AE4C38..0x00AE5280) repeats
// its 22 slots with the no-op defaults below folded to 0x005BDCF0 (ret), 0x00455850 (ret 4),
// 0x00738C90 (ret 8) and 0x0041D430 (ret 0x10). The dispatcher calls slot 8 on its active handler
// in 0x00433C50.
class FeslUnknown_0041D430 : public FeslUnknown_004311C0
{
  public:
    virtual void vf0C()
    {
    }
    virtual void vf10()
    {
    }
    virtual void vf14()
    {
    }
    virtual void vf18()
    {
    }
    virtual void vf1C()
    {
    }
    virtual void vf20()
    {
    }
    virtual void vf24()
    {
    }
    virtual void vf28(int)
    {
    }
    virtual void vf2C(bool)
    {
    }
    virtual void vf30()
    {
    }
    virtual void vf34(int, int)
    {
    }
    virtual void vf38(int, int, int, int)
    {
    }
    virtual void vf3C(int)
    {
    }
    virtual void vf40(const char *)
    {
    }
    virtual void vf44(const FeslUnknown_00431710 *)
    {
    }
    virtual void vf48(int)
    {
    }
    virtual void vf4C()
    {
    }
    virtual void vf50(); // 0x004322B0 (forwards to the dispatcher)
    virtual void vf54(); // 0x004322B0

    // 0x00433F20: on statuses 0/1 of the session settings (and no +0x12A), enters state 16 with the status (1)
    // or reports error -220; false otherwise. Handler 12 (0x00434950) and the login callback 0x004341F0 call it.
    bool FUN_00433F20(int status);

    int unk0C; // zeroed by every allocation in 0x00432E20
};

typedef char FeslUnknown_0041D430_size[sizeof(FeslUnknown_0041D430) == 0x10 ? 1 : -1];
} // namespace Fesl
