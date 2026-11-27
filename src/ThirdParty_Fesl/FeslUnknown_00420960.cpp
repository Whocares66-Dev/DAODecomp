#include "Fesl/FeslUnknown_00420960.h"
#include <intrin.h>
#include <string.h>

namespace Fesl
{

// FUNCTION: 0x00420780
bool FeslUnknown_00420780::FUN_00420780(const FeslUnknown_00420780& other)
{
    if (strcmp(name, other.name) != 0)
        return false;
    if (id)
        return id == other.id;
    return strcmp(qualifier, other.qualifier) == 0;
}

// FUNCTION: 0x00420960
FeslUnknown_00420960::Slot* FeslUnknown_00420960::FUN_00420960()
{
    for (int i = 0; i < 0x20; ++i) {
        if (!slots[i].used) {
            slots[i].used = true;
            if (i + 1 > count)
                count = i + 1;
            return &slots[i];
        }
    }
    return 0;
}

// FUNCTION: 0x004209A0
FeslUnknown_00420960::Slot* FeslUnknown_00420960::FUN_004209A0(FeslUnknown_00420780* value)
{
    int i = 0;
    if (value) {
        int limit = count;
        Slot* record = slots;
        for (;;) {
            _ReadWriteBarrier();
            if (!value || i >= limit)
                break;
            if (record->used && value->FUN_00420780(record->key))
                return record;
            ++i;
            ++record;
        }
    }
    return 0;
}

} // namespace Fesl
