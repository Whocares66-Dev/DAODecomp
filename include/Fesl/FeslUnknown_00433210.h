#pragma once

#include <Fesl/FeslUnknown_00442DD0.h>

namespace Fesl {

// 0x00433970 constructs this object twice, at +0x08 and +0x48.
// The vftable 0x00AE52EC has one slot and no RTTI.
class FeslUnknown_00433210 {
public:
    typedef void (__thiscall *Callback)(void*);

    FeslUnknown_00433210();
    virtual ~FeslUnknown_00433210() throw(); // scalar deleting destructor at 0x00433920
    void FUN_00433210(Callback callback); // 0x00433210

    FeslUnknown_00442DD0 entries;
    void* extraEntry;
    unsigned dispatchDepth;
};

typedef char FeslUnknown_00433210_extra_entry_offset[
    offsetof(FeslUnknown_00433210, extraEntry) == 0x38 ? 1 : -1];
typedef char FeslUnknown_00433210_size[sizeof(FeslUnknown_00433210) == 0x40 ? 1 : -1];

}
