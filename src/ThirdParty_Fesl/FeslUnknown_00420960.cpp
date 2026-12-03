// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00420960.h"
#include "TransactorImpl.h"
#include <intrin.h>
#include <string.h>

extern Fesl::FeslUnknown_00420780 DAT_00BF17C8;
extern Fesl::FeslUnknown_00420780 DAT_00BF172C;
extern Fesl::FeslUnknown_00420780 DAT_00BF1738;
extern Fesl::FeslUnknown_00420780 DAT_00BF1744;

namespace Fesl
{

// FUNCTION: 0x00420780
bool FeslUnknown_00420780::FUN_00420780(const FeslUnknown_00420780 &other)
{
    if (strcmp(name, other.name) != 0)
        return false;
    if (id)
        return id == other.id;
    return strcmp(qualifier, other.qualifier) == 0;
}

} // namespace Fesl

// FUNCTION: 0x004209A0
TransactorImpl::Slot *TransactorImpl::FUN_004209A0(Fesl::FeslUnknown_00420780 *value)
{
    int i = 0;
    if (value)
    {
        int limit = slotCount;
        Slot *record = slots;
        for (;;)
        {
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

